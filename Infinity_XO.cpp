//
// Created by israa on 05/12/2026.
//

#include "Infinity_XO.h"
#include <iostream>
#include <limits>

namespace {
    constexpr int BOARD_SIZE = 3;
    constexpr int MAX_HISTORY_SIZE = 6;
    constexpr char BLANK = ' ';
}

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(BOARD_SIZE, BOARD_SIZE, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (static_cast<int>(move_order.size()) >= MAX_HISTORY_SIZE) {
        auto oldest = move_order.front();
        move_order.pop();
        board[oldest.first][oldest.second] = BLANK;
    }

    board[x][y] = sym;
    move_order.push({x, y});
    ++n_moves;

    return true;
}

bool InfinityBoard::has_winning_line(char symbol) const {
    if (symbol == BLANK) {
        return false;
    }

    for (int i = 0; i < BOARD_SIZE; ++i) {
        if ((board[i][0] == symbol &&
             board[i][1] == symbol &&
             board[i][2] == symbol) ||
            (board[0][i] == symbol &&
             board[1][i] == symbol &&
             board[2][i] == symbol)) {
            return true;
        }
    }

    return
        (board[0][0] == symbol &&
         board[1][1] == symbol &&
         board[2][2] == symbol) ||
        (board[0][2] == symbol &&
         board[1][1] == symbol &&
         board[2][0] == symbol);
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_line(player.get_symbol());
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool InfinityBoard::is_lose(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(rows * columns);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

InfinityUI::InfinityUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityUI::setup_players() {
    auto create_player = [this](
        const std::string& label,
        char symbol
    ) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        while (type == bgf::PlayerType::AI) {
            display_message(
                "Smart AI is not available yet. Choose Human or Random."
            );
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }

        return std::make_shared<bgf::Player<char>>(
            name,
            symbol,
            bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
InfinityUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0;
    int y = 0;

    std::cout << "\n"
              << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x >= BOARD_SIZE ||
           y < 0 || y >= BOARD_SIZE) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout
            << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
