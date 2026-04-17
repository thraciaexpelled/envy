cmake_minimum_required(VERSION 3.16)

project(envyc VERSION 0.1.0)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(envyc_compiler compiler.c)
add_library(envyc_scanner scanner.c)

add_executable(envyc main.c)

target_link_libraries(envyc PRIVATE envyc_compiler envyc_scanner)
