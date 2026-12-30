/**
 * @file    Model.cpp
 * @brief   What the face shows, fed by the service's messages.
 */

#include "gui/model/Model.hpp"
#include "gui/model/ModelListener.hpp"

#include <ctime>

#include "SDK/Kernel/KernelProviderGUI.hpp"
#include "SDK/Messages/MessageGuard.hpp"
#include "SDK/Port/LVGL/LvglPort.hpp"

#include "Commands.hpp"

#define LOG_MODULE_PRX      "Model"
#define LOG_MODULE_LEVEL    LOG_LEVEL_INFO
#include "SDK/UnaLogger/Logger.h"

Model::Model()
    : mKernel(SDK::KernelProviderGUI::GetInstance().getKernel())
{
    SDK::LVGL::Port::GetInstance().setAppLifeCycleCallback(this);
    SDK::LVGL::Port::GetInstance().setCustomMessageHandler(this);

    mTime = now();
}

WallTime Model::now()
{
    std::tm local {};
    std::time_t utc = std::time(nullptr);

#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&local, &utc);
#else
    localtime_r(&utc, &local);
#endif

    return { static_cast<uint8_t>(local.tm_hour),
             static_cast<uint8_t>(local.tm_min),
             static_cast<uint8_t>(local.tm_mday),
             static_cast<uint8_t>(local.tm_wday),
             static_cast<uint8_t>(local.tm_mon) };
}

void Model::adopt(const WallTime& time)
{
    if (mTime == time) {
        return;
    }
    mTime = time;
    if (mListener) {
        mListener->onTime(mTime);
    }
}

void Model::onStart()
{
    LOG_INFO("Started\n");
}

void Model::onResume()
{
    // The face may have been off screen across a minute boundary.
    adopt(now());

    // Settings changes are not reported, and messages sent while suspended may
    // have been dropped, so ask the service to send everything again. The port
    // has already invalidated the whole screen.
    SDK::send_msg<CustomMessage::Refresh>(mKernel);
}

void Model::onSuspend()
{
}

void Model::onStop()
{
    LOG_INFO("Stopped\n");
}

bool Model::customMessageHandler(SDK::MessageBase* message)
{
    if (!message) {
        return false;
    }

    switch (message->getType()) {
        case CustomMessage::TIME: {
            auto* msg = static_cast<CustomMessage::Time*>(message);
            adopt(WallTime{ msg->hour, msg->minute, msg->mday, msg->wday, msg->mon });
        } break;

        case CustomMessage::BATTERY: {
            auto* msg = static_cast<CustomMessage::Battery*>(message);
            if (mBatteryLevel != msg->level) {
                mBatteryLevel = msg->level;
                if (mListener) {
                    mListener->onBatteryLevel(mBatteryLevel);
                }
            }
        } break;

        case CustomMessage::HEALTH: {
            auto* msg = static_cast<CustomMessage::Health*>(message);
            const DailyHealth health{ msg->steps, msg->activityMinutes,
                                      msg->bpm, msg->avgBpm,
                                      msg->spo2, msg->hasSpo2 };
            if (!(mHealth == health)) {
                mHealth = health;
                if (mListener) {
                    mListener->onHealth(mHealth);
                }
            }
        } break;

        case CustomMessage::ENVIRONMENT: {
            auto* msg = static_cast<CustomMessage::Environment*>(message);
            if (!(mEnv == msg->data)) {
                mEnv = msg->data;
                if (mListener) {
                    mListener->onEnvironment(mEnv);
                }
            }
        } break;

        case CustomMessage::CLOCK_FORMAT: {
            auto* msg = static_cast<CustomMessage::ClockFormat*>(message);
            const ClockStyle style{ msg->is12h, msg->monthFirst };
            if (!(mStyle == style)) {
                mStyle = style;
                if (mListener) {
                    mListener->onClockStyle(mStyle);
                }
            }
        } break;

        default:
            break;
    }

    return true;
}
