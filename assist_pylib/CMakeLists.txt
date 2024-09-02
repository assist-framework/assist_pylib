cmake_minimum_required(VERSION 3.5)
project(assist_pylib)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_FIND_LIBRARY_SUFFIXES ".so" ".a")
add_compile_options(-Wall -Wextra -Wpedantic -Wno-missing-field-initializers)
set(CMAKE_CXX_FLAGS -Wl,--no-as-needed)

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
# find_package(PythonInterp 3 REQUIRED)
# find_package(PythonLibs 3 REQUIRED)
find_package(assist_core REQUIRED )

include_directories(${Python3_INCLUDE_DIRS})

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES} ${SCENE_FILES})
target_link_libraries(${PROJECT_NAME} assist_core ${Python3_LIBRARIES} Python3::NumPy)
#target_link_options(${PROJECT_NAME} PUBLIC "LINKER:-export-dynamic")

assist_create_plugin(${PROJECT_NAME})
