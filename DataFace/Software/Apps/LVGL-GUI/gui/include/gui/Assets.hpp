/**
 * @file    Assets.hpp
 * @brief   Declarations of the fonts and images generated from assets/assets.json.
 */

#ifndef ASSETS_HPP
#define ASSETS_HPP

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

LV_FONT_DECLARE(poppins_semibold_60);
LV_FONT_DECLARE(poppins_semibold_15);
LV_FONT_DECLARE(poppins_medium_14);

LV_IMAGE_DECLARE(icon_steps);
LV_IMAGE_DECLARE(icon_activity);
LV_IMAGE_DECLARE(icon_hr);

#ifdef __cplusplus
} // extern "C"
#endif

#endif // ASSETS_HPP
