cmake_minimum_required(VERSION 3.20)
project(FCAI_OOP_Assignment_3)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/6.12.0/mingw_64")
find_package(Qt6 REQUIRED COMPONENTS Widgets)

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

        Pyramid_XO.cpp
        Pyramid_XO.h
)

add_executable(BoardGames_GUI
        main_gui.cpp
        Diamond_XO.cpp
        FiveByFive_XO.cpp
        FourByFour.cpp
        FourInARow_Game.cpp
        Infinity_XO.cpp
        Memory_XO.cpp
        Misere_XO.cpp
        Numerical_XO.cpp
        Pyramid_XO.cpp
        SUS_Game.cpp
        Word_XO.cpp
        Theme.h
        GameSession.h
        GameSession.cpp
        PlayerSetupDialog.h
        PlayerSetupDialog.cpp
        MainWindow.h
        MainWindow.cpp
)

target_link_libraries(BoardGames_GUI PRIVATE Qt6::Widgets)

add_custom_command(TARGET BoardGames_GUI POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/dic.txt
        $<TARGET_FILE_DIR:BoardGames_GUI>/dic.txt
)

if(WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${CMAKE_PREFIX_PATH}/bin")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET BoardGames_GUI POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations "$<TARGET_FILE:BoardGames_GUI>"
        )
    endif()
endif()
