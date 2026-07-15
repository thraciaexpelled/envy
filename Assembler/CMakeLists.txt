cmake_minimum_required(VERSION 3.14)
project(envy-cpp VERSION 0.3.0)

add_compile_options(-Wall -Wextra -O0 -ggdb)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(EnvyAssemblerCore Source/Assembler.cpp)
target_include_directories(EnvyAssemblerCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_include_directories(EnvyAssemblerCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/../Vendor)

add_executable(Envy Source/Main.cpp)

target_link_libraries(Envy PRIVATE EnvyAssemblerCore)
