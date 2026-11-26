cmake_minimum_required(VERSION 3.10)
project(assist_pylib)

set(CMAKE_CXX_STANDARD 20)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

file(GLOB_RECURSE SCENE_FILES
    "scenes/*.flow"
    "scenes/*.flow.view"
)

find_package(Python3 COMPONENTS Interpreter Development NumPy REQUIRED)
find_package(assist_core REQUIRED )

include_directories(${Python3_INCLUDE_DIRS})

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES} ${SCENE_FILES})
target_link_libraries(${PROJECT_NAME} assist_core Python3::Python Python3::NumPy)

if(WIN32)
    get_filename_component(_assist_python_runtime_dir "${Python3_EXECUTABLE}" DIRECTORY)
    file(GLOB _assist_python_runtime_dlls "${_assist_python_runtime_dir}/python*.dll")
    if(_assist_python_runtime_dlls)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${_assist_python_runtime_dlls}
                    "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
            COMMAND_EXPAND_LISTS
        )
    endif()
endif()

assist_create_plugin(${PROJECT_NAME}
    description [[In-process Python runtime and NumPy bridge for Assist]]
    icon [[
rect-filled 82 92 300 254 blue
rect-filled 212 258 430 420 yellow
circle-filled 138 142 16 white
circle-filled 374 370 16 darkgray
line 212 210 300 210 10 lightblue
line 212 302 300 302 10 orange
text 256 256 78 white Py
]])
