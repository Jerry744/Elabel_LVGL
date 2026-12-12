# Keep LVGL's exported font symbols (including LV_FONT_DEFAULT) and link exactly
# one object per size. Dependency sources and the SquareLine exports stay intact.
function(elabel_use_tabular_fonts)
    idf_build_get_property(components BUILD_COMPONENTS)
    if(lvgl__lvgl IN_LIST components)
        set(lvgl_component lvgl__lvgl)
    else()
        set(lvgl_component lvgl)
    endif()
    idf_component_get_property(lvgl_target ${lvgl_component} COMPONENT_LIB)
    idf_build_get_property(python PYTHON)

    get_target_property(sources ${lvgl_target} SOURCES)
    set(original_fonts ${sources})
    list(FILTER original_fonts INCLUDE REGEX "/lv_font_montserrat_[0-9]+[.]c$")
    if(NOT original_fonts)
        message(FATAL_ERROR "Cannot find LVGL's built-in Montserrat fonts")
    endif()

    set(tools "${CMAKE_CURRENT_FUNCTION_LIST_DIR}/../tools")
    set(generated "${CMAKE_CURRENT_BINARY_DIR}/elabel-tabular-fonts")
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
        "${tools}/tabular_digits.py" "${tools}/montserrat_tnum.json" ${original_fonts})
    execute_process(
        COMMAND "${python}" "${tools}/tabular_digits.py" apply "${generated}" ${original_fonts}
        RESULT_VARIABLE result
    )
    if(NOT result STREQUAL "0")
        message(FATAL_ERROR "Failed to generate Elabel's tabular fonts")
    endif()

    list(REMOVE_ITEM sources ${original_fonts})
    foreach(original IN LISTS original_fonts)
        get_filename_component(name "${original}" NAME)
        list(APPEND sources "${generated}/${name}")
    endforeach()
    set_property(TARGET ${lvgl_target} PROPERTY SOURCES "${sources}")
endfunction()
