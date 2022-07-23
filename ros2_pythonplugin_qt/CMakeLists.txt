cmake_minimum_required(VERSION 3.5)
project(ros2_pythonplugin_qt)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package( Eigen3 REQUIRED )
include_directories(${EIGEN3_INCLUDE_DIR})

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)


set(CMAKE_AUTOMOC ON)
find_package(Qt5 COMPONENTS Core Widgets OpenGL REQUIRED)
find_package(ros2_flow_qt REQUIRED)
find_package(ros2_pythonplugin REQUIRED)

find_package(PythonInterp 3 REQUIRED)
find_package(PythonLibs 3 REQUIRED)
include_directories(${PYTHON_INCLUDE_DIRS})

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} ros2_flow_qt ros2_pythonplugin Qt5::Core Qt5::Widgets Qt5::OpenGL ${PYTHON_LIBRARIES})

create_package()
