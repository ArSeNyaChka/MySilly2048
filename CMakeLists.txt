cmake_minimum_required(VERSION 4.1)
project(FourteenEightyEight)

set(CMAKE_CXX_STANDARD 20)

add_executable(FourteenEightyEight main.cpp
        playing_field.cpp
        input.cpp
        game.cpp
        render.cpp)
