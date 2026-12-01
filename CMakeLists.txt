cmake_minimum_required(VERSION 3.28)
project(aoc2026 DESCRIPTION "Advent of Code 2026" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(AOC_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

add_library(aoc INTERFACE)
target_include_directories(aoc INTERFACE src)
target_compile_definitions(aoc INTERFACE
    AOC_INPUT_DIR="${PROJECT_SOURCE_DIR}/inputs"
    # Bounds-checked operator[], iterators, optional access, ... in Debug builds.
    $<$<CONFIG:Debug>:_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG>
    $<$<CONFIG:Debug>:_GLIBCXX_ASSERTIONS>)

if(MSVC)
    target_compile_options(aoc INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(aoc INTERFACE
        -Wall -Wextra -Wpedantic
        -Wshadow -Wconversion -Wsign-conversion -Wdouble-promotion
        -Wold-style-cast -Wcast-align -Wnull-dereference
        -Wnon-virtual-dtor -Woverloaded-virtual
        -Wimplicit-fallthrough -Wformat=2)
    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        target_compile_options(aoc INTERFACE
            -Wduplicated-cond -Wduplicated-branches -Wlogical-op -Wuseless-cast)
    endif()
endif()

if(AOC_SANITIZE)
    target_compile_options(aoc INTERFACE -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    target_link_options(aoc INTERFACE -fsanitize=address,undefined)
endif()

enable_testing()

file(GLOB days CONFIGURE_DEPENDS "${PROJECT_SOURCE_DIR}/src/days/day*.cpp")
foreach(source IN LISTS days)
    cmake_path(GET source STEM day)
    add_executable(${day} ${source})
    target_link_libraries(${day} PRIVATE aoc)
    add_test(NAME ${day} COMMAND ${day} --test)
endforeach()
