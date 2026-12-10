#include "menu.h"
#include "BoardGame_Framework.h"
#include "Numerical_XO.h"
#include "Infinity_XO.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"

#include <iostream>
#include <limits>
#include <memory>

void GameMenu::displayMenu() const {

    std::cout << "\n==============================\n"
              << "   FCAI Board Games Menu\n"
              << "==============================\n"
              << "1. Numerical Tic-Tac-Toe\n"
              << "2. Infinity  Tic-Tac-Toe\n"
              << "3. SUS\n"
              << "4. Four-in-a-row\n"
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
                playNumerical();
                break;
            case 2:
                playInfinity();
                break;
            case 3:
                playSUS();
                break;
            case 4:
                playFourInARow();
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
