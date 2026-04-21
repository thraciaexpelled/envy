cmake_minimum_required(VERSION 3.14)
project(envy-cpp VERSION 0.1.0)

add_compile_options(-Wall -Wextra -O0 -ggdb)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(EnvyCompilerCore Source/Compiler.cpp Source/Scanner.cpp)
add_executable(EnvyCompile Source/Main.cpp)

target_link_libraries(EnvyCompile PRIVATE EnvyCompilerCore)
