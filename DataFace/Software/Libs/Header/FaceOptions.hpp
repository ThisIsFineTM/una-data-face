/**
 * @file    FaceOptions.hpp
 * @brief   The face's own options, set from the phone.
 */

#ifndef FACE_OPTIONS_HPP
#define FACE_OPTIONS_HPP

#include "SDK/Kernel/Kernel.hpp"

#include "Readings.hpp"

struct FaceOptions {
    ClockOption clock   = ClockOption::WATCH;
    bool        celsius = false;
    bool        inHg    = false;

    /// Read app_config.json. Anything missing or unusable takes its default.
    static FaceOptions load(const SDK::Kernel& kernel);
};

#endif // FACE_OPTIONS_HPP
