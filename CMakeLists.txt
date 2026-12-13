
cmake_minimum_required(VERSION 3.20)
project(FCAI_OOP_Assignment_3)

set(CMAKE_CXX_STANDARD 17)

add_executable(FCAI_OOP_Assignment_3
        main.cpp
        menu.cpp
        menu.h
        BoardGame_Framework.h

        Infinity_XO.cpp
        Infinity_XO.h

        Numerical_XO.cpp
        Numerical_XO.h

        Memory_XO.cpp
        Memory_XO.h

        SUS_Game.cpp
        SUS_Game.h

        FourInARow_Game.cpp
        FourInARow_Game.h

        FourByFour.cpp
        FourByFour.h

        FiveByFive_XO.cpp
        FiveByFive_XO.h

        Word_XO.cpp
        Word_XO.h

        Misere_XO.cpp
        Misere_XO.h

        SmartAI_Player.cpp
        SmartAI_Player.h
        Pyramid_XO.cpp
        Pyramid_XO.h
)
