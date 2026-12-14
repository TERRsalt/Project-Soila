cmake_minimum_required(VERSION 3.28)
project(Project-Solia CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(${PROJECT_NAME} source/main.cpp
    source/camera.cpp
    source/chunk.cpp

    source/display.cpp

    source/player.cpp

    source/shaders.cpp
)

set(RAYLIB_DIR ${CMAKE_SOURCE_DIR}/vendor/raylib-6.2_linux_amd64)
target_include_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_DIR}/include)
target_link_directories(${PROJECT_NAME} PRIVATE ${RAYLIB_DIR}/lib)
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)