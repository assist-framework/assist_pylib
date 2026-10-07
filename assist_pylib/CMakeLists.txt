cmake_minimum_required(VERSION 3.10)
project(assist_pylib)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_FIND_LIBRARY_SUFFIXES ".so" ".a")
add_compile_options(-Wno-missing-field-initializers)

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
