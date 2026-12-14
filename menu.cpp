#include "menu.h"
#include "BoardGame_Framework.h"
#include "Numerical_XO.h"
#include "Infinity_XO.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "Memory_XO.h"
#include "Misere_XO.h"
#include "Diamond_XO.h"
#include "FourByFour.h"
#include "FiveByFive_XO.h"
#include "Word_XO.h"
#include "Pyramid_XO.h"

#include <iostream>
#include <limits>
#include <memory>


void GameMenu::displayMenu() const {

    std::cout << "\n==============================\n"
              << "   FCAI Board Games Menu\n"
              << "==============================\n"
              << "1. SUS\n"
              << "2. Four-in-a-row\n"
              << "3. 5X5 Tic-Tac-Tae\n"
              << "4. Word Tic-Tac-Toe\n"
              << "5. Misere Tic-Tac-Toe\n"
              << "6. Diamond Tic-Tac-Toe\n"
              << "7. 4X4 Tic-Tac-Toe\n"
              << "8. Pyramid Tic-Tac-Toe\n"
              << "9. Numerical Tic-Tac-Toe\n"
              << "10. Infinity Tic-Tac-Toe\n"
              << "11. Memory Tic-Tac-Toe\n"
              << "0. Exit\n"
              << "Choose a game: ";

}

void GameMenu::run() {
    while (true) {
        displayMenu();

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input! Please try again!\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Exiting..!\n";
            break;
        }

        switch (choice) {
            case 1:
                playSUS();
                break;
            case 2:
                playFourInARow();
                break;
            case 3:
                playFiveByFive();
                break;
            case 4:
                playWord();
                break;
            /*case 5:
                play_misere();
                break;
            case 6 : 
                play_diamond();
                */
            case 7:
                playFourByFour();
                break;
            case 8:
                playPyramid();
                break;
            case 9:
                playNumerical();
                break;
            case 10:
                playInfinity();
                break;
            case 11:
                playMemory();
                break;

            default:
                std::cout << "Invalid input! Please try again!\n";
                break;


        }


    }
}

void GameMenu::playNumerical() {
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();

}

void GameMenu::playInfinity() {
    auto ui = std::make_shared<InfinityUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

}

void GameMenu::playSUS() {
    auto ui = std::make_shared<bgf::SUSUI>();
    auto board = std::make_shared<bgf::SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

}

void GameMenu::playFourInARow() {
    auto ui = std::make_shared<bgf::FourInARowUI>();
    auto board = std::make_shared<bgf::FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

}

void GameMenu::playMemory() {
    auto ui = std::make_shared<bgf::MemoryUI>();
    auto board = std::make_shared<bgf::MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::playFiveByFive() {
    auto ui = std::make_shared<bgf::FiveByFiveUI>();
    auto board = std::make_shared<bgf::FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::playWord() {
    auto ui = std::make_shared<bgf::WordUI>();
    auto board = std::make_shared<bgf::WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::playFourByFour() {
    auto ui = std::make_shared<FourByFourUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void GameMenu::playPyramid() {
    auto ui = std::make_shared<PyramidUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}