if(CMAKE_BUILD_EARLY_EXPANSION)
    idf_component_register(REQUIRES lvgl)
    return()
endif()

if(NOT ELABEL_UI_LOCALE MATCHES "^(en|zh)$")
    message(FATAL_ERROR "Elabel UI requires ELABEL_UI_LOCALE=en or zh")
endif()

set(locale_dir "i18n/${ELABEL_UI_LOCALE}/firmware")
file(GLOB ui_sources CONFIGURE_DEPENDS
    "firmware/components/*.c"
    "firmware/screens/*.c"
    "firmware/images/*.c"
    "firmware/fonts/*.c"
    "${locale_dir}/images/*.c"
)

idf_component_register(
    SRCS "firmware/ui.c" "firmware/ui_helpers.c" ${ui_sources}
    INCLUDE_DIRS "firmware" "firmware/components"
    PRIV_INCLUDE_DIRS "${locale_dir}"
    REQUIRES lvgl
)
