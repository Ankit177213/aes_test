cmake_minimum_required(VERSION 3.16)

project(hello_world
    VERSION 1.0
    LANGUAGES C
)

# Enforce C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# aes static lib
add_library(aes STATIC
    third_party/aes/aes.c
)

target_include_directories(aes PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/aes
)

# Collect project .c files
file(GLOB PROJECT_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

# Create executable
add_executable(hello_world
    ${PROJECT_SOURCES}
)

# Include directories
target_include_directories(hello_world PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)

# GCC warning flags
target_compile_options(hello_world PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(hello_world PRIVATE aes)

message(STATUS "CMake generator: ${CMAKE_GENERATOR}")
