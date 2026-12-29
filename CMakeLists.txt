cmake_minimum_required(VERSION 3.23)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(PROJECT_NAME VirtualSoundboard)

add_compile_options(-Wall -Wextra)

project(${PROJECT_NAME} LANGUAGES C CXX)

add_subdirectory(external)
add_subdirectory(src)