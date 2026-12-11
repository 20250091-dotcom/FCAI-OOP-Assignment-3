cmake_minimum_required(VERSION 3.20)
project(FCAI_OOP_Assignment_3)

set(CMAKE_CXX_STANDARD 17)

add_executable(FCAI_OOP_Assignment_3
        main.cpp
        menu.cpp
        menu.h
        Infinity_XO.cpp
        Numerical_XO.cpp
        Memory_XO.h
        Memory_XO.cpp
        SUS_Game.cpp
        SUS_Game.h
        FourInARow_Game.cpp
        FourInARow_Game.h
        SmartAI_Player.h
        SmartAI_Player.cpp
)
