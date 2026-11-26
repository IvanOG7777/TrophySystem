cmake_minimum_required(VERSION 3.28)

project(TrophySystem)

set (CMAKE_CXX_STANDARD 26)

add_executable(main
        Header/gl_utils.h
        Header/missile.h
        Header/tank.h
        Header/trophy_system.h
        Header/vec2.h

        Source/gl_utils.cpp
        Source/missile.cpp
        Source/tank.cpp
        Source/trophy_system.cpp
        Source/main.cpp
        Source/glad.c
)

target_include_directories(main PRIVATE
        ${CMAKE_SOURCE_DIR}/Libraries/include
)

target_link_libraries(main PRIVATE
        ${CMAKE_SOURCE_DIR}/Libraries/lib/glfw3.lib
        opengl32
)