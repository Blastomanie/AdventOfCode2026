cmake_minimum_required(VERSION 3.20)
project(AdventOfCodeTemplate VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(WITH_OGL "Compile the project with OGL modules" OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

if(WITH_OGL)
    include(cmake/Dependencies.cmake)
endif()

add_subdirectory(libs)
find_package(Eigen3 3.3 REQUIRED)

file(GLOB DAY_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/day*.cpp)

add_executable(main
    src/main.cpp
    ${DAY_SOURCES}
)

target_link_libraries(main PRIVATE
    aoc
    Eigen3::Eigen
)

if(WITH_OGL)
    target_link_libraries(main PRIVATE
        ogl
    )
endif()

target_compile_definitions(main PRIVATE
    INPUTS_DIR="${CMAKE_SOURCE_DIR}/inputs" 
)

if(MSVC)
    target_compile_options(main PRIVATE /W4)
else()
    target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)
endif()