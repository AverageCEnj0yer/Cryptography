cmake_minimum_required(VERSION 3.20)

project(Lab_4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(add_exe target)

    add_executable(${target} ${ARGN})

    target_include_directories(${target} PRIVATE include)

    target_compile_options(${target} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
        -Wshadow
        -Wconversion
        -Wsign-conversion
        -Wnull-dereference
    )

endfunction()

add_exe(lab4 src/main.cpp src/des.cpp)
