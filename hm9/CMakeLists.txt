cmake_minimum_required(VERSION 3.21)
project(hm9 C)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

add_executable(hm9 main.c myarrfunc.c)
set_target_properties(hm9 PROPERTIES OUTPUT_NAME main)
target_include_directories(hm9 PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")