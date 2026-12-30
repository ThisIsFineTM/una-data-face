/**
 * @file    GuiApp.cpp
 * @brief   Data Face GUI entry: builds the model and shows the screen.
 */

#include <new>

#include "gui/Assets.hpp"
#include "gui/model/Model.hpp"
#include "gui/screens/MainScreen.hpp"

#include "SDK/GUI/LVGL/Draw.hpp"

namespace
{
// Constructed in place, so nothing touches the kernel before main() binds it.
alignas(Model)      uint8_t sModelStorage[sizeof(Model)];
alignas(MainScreen) uint8_t sScreenStorage[sizeof(MainScreen)];
} // namespace

/// Keeps LVGL's built-in Montserrat out of the link.
extern "C" const lv_font_t* una_lvgl_default_font(void)
{
    return &poppins_medium_14;
}

extern "C" void una_lvgl_app_init(void)
{
    SDK::LVGL::Draw::init();
    Model*      model  = new (sModelStorage) Model();
    MainScreen* screen = new (sScreenStorage) MainScreen(*model);
    lv_screen_load(screen->root());
}
