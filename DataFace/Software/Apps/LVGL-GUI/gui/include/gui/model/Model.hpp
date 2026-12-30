/**
 * @file    Model.hpp
 * @brief   What the face shows, fed by the service's messages.
 */

#ifndef MODEL_HPP
#define MODEL_HPP

#include "SDK/Interfaces/ICustomMessageHandler.hpp"
#include "SDK/Interfaces/IGuiLifeCycleCallback.hpp"
#include "SDK/Kernel/Kernel.hpp"

#include "gui/model/Types.hpp"

#include "Commands.hpp"

class ModelListener;

class Model : public SDK::Interface::IGuiLifeCycleCallback,
              public SDK::Interface::ICustomMessageHandler
{
public:
    Model();

    void bind(ModelListener* listener) { mListener = listener; }

    WallTime    currentTime() const  { return mTime; }
    ClockStyle  clockStyle() const   { return mStyle; }
    uint8_t     batteryLevel() const { return mBatteryLevel; }
    DailyHealth health() const       { return mHealth; }
    CustomMessage::EnvironmentData environment() const { return mEnv; }

private:
    // IGuiLifeCycleCallback. The LVGL port calls these on the drawing thread.
    void onStart() override;
    void onResume() override;
    void onSuspend() override;
    void onStop() override;

    // ICustomMessageHandler
    bool customMessageHandler(SDK::MessageBase* message) override;

    /// Local time from libc, for the moments no push is due.
    static WallTime now();

    /// Take a reading, and tell the screen if it differs from the last.
    void adopt(const WallTime& time);

    ModelListener*     mListener = nullptr;
    const SDK::Kernel& mKernel;

    WallTime    mTime {};
    ClockStyle  mStyle {};
    DailyHealth mHealth {};
    CustomMessage::EnvironmentData mEnv {};
    uint8_t     mBatteryLevel = 0;
};

#endif // MODEL_HPP
