# Sources and include directories of the Data Face LVGL GUI process. The
# generated font and image C files under assets/ are committed, so no converter
# is needed to build. To regenerate them after editing assets/assets.json:
#   python3 $UNA_SDK/Utilities/Scripts/lvgl_assets/lvgl_assets.py assets/assets.json
file(GLOB_RECURSE GUI_APP_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_CURRENT_LIST_DIR}/gui/src/*.cpp
    ${CMAKE_CURRENT_LIST_DIR}/assets/fonts/*.c
    ${CMAKE_CURRENT_LIST_DIR}/assets/images/*.c
)

set(GUI_APP_INCLUDE_DIRS
    ${CMAKE_CURRENT_LIST_DIR}/gui/include
)
