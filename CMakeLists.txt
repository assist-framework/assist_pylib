add_subdirectory(assist_pylib)

find_package(assist_imgui QUIET)
if(assist_imgui_FOUND)
    add_subdirectory(assist_pylib_widget)
endif()

