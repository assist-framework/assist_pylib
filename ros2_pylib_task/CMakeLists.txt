cmake_minimum_required(VERSION 3.5)
project(ros2_pylib_task)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_FIND_LIBRARY_SUFFIXES ".so" ".a")
add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

find_package(PythonInterp 3 REQUIRED)
find_package(PythonLibs 3 REQUIRED)
find_package(ros2_flow REQUIRED )
find_package(ros2_pylib REQUIRED )
find_package(ros2_pylib_data REQUIRED )


include_directories(${PYTHON_INCLUDE_DIRS})

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} ros2_flow ros2_pylib ros2_pylib_data ${PYTHON_LIBRARIES} )
#target_link_options(${PROJECT_NAME} PUBLIC "LINKER:-export-dynamic")
create_package()
