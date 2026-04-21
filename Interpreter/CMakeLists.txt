cmake_minimum_required(VERSION 3.14)
project(envy-cpp VERSION 0.2.0)

add_compile_options(-Wall -Wextra -O0 -ggdb)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(EnvyCompilerCore Source/Compiler.cpp Source/Scanner.cpp)
target_include_directories(EnvyCompilerCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)

get_target_property(INCLUDE_DIRS EnvyCompilerCore INCLUDE_DIRECTORIES)
message(STATUS "Include directories: ${INCLUDE_DIRS}")


add_executable(EnvyCompile Source/Main.cpp)

target_link_libraries(EnvyCompile PRIVATE EnvyCompilerCore)
