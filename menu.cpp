#include "menu.h"
#include "BoardGame_Framework.h"
#include "Numerical_XO.h"
#include "Infinity_XO.h"

#include <iostream>
#include <limits>
#include <memory>

void GameMenu::displayMenu() const {

    std::cout << "\n==============================\n"
              << "   FCAI Board Games Menu\n"
              << "==============================\n"
              << "1. Numerical Tic-Tac-Toe\n"
              << "2. Infinity  Tic-Tac-Toe\n"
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
