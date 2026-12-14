#include "Pyramid_XO.h"
#include "SmartAI_Player.h"
#include <iostream>
#include <limits>
#include <algorithm>

// Board
PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    // Check if the cell belongs to the pyramid
    bool valid_cell =
        (x == 0 && y == 2) ||
        (x == 1 && y >= 1 && y <= 3) ||
        (x == 2 && y >= 0 && y <= 4);

    if (!valid_cell || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;

    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    // Horizontal lines
    if (board[1][1] == s && board[1][2] == s && board[1][3] == s)
        return true;

    if (board[2][0] == s && board[2][1] == s && board[2][2] == s)
        return true;

    if (board[2][1] == s && board[2][2] == s && board[2][3] == s)
        return true;

    if (board[2][2] == s && board[2][3] == s && board[2][4] == s)
        return true;

    // Vertical line
    if (board[0][2] == s && board[1][2] == s && board[2][2] == s)
        return true;

    // Diagonal lines
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    if (board[0][2] == s && board[1][3] == s && board[2][4] == s)
        return true;

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    // Top row
    if (board[0][2] == BLANK) {
        moves.emplace_back(0, 2, symbol);
    }

    // Middle row
    for (int j = 1; j <= 3; ++j) {
        if (board[1][j] == BLANK) {
            moves.emplace_back(1, j, symbol);
        }
    }

    // Bottom row
    for (int j = 0; j <= 4; ++j) {
        if (board[2][j] == BLANK) {
            moves.emplace_back(2, j, symbol);
        }
    }

    return moves;
}

// evaluation
int PyramidBoard::evaluate_board(char ai_symbol, char opponent_symbol) const {
    const int lines[7][3][2] = {
        {{1, 1}, {1, 2}, {1, 3}},
        {{2, 0}, {2, 1}, {2, 2}},
        {{2, 1}, {2, 2}, {2, 3}},
        {{2, 2}, {2, 3}, {2, 4}},
        {{0, 2}, {1, 2}, {2, 2}},
        {{0, 2}, {1, 1}, {2, 0}},
        {{0, 2}, {1, 3}, {2, 4}}
    };

    int score = 0;

    for (const auto& line : lines) {
        int ai_count = 0;
        int opponent_count = 0;

        for (int i = 0; i < 3; ++i) {
            int x = line[i][0];
            int y = line[i][1];

            if (board[x][y] == ai_symbol) {
                ++ai_count;
            }
            else if (board[x][y] == opponent_symbol) {
                ++opponent_count;
            }
        }

        if (ai_count > 0 && opponent_count == 0) {
            if (ai_count == 2)
                score += 100;
            else if (ai_count == 1)
                score += 10;
        }
        else if (opponent_count > 0 && ai_count == 0) {
            if (opponent_count == 2)
                score -= 100;
            else if (opponent_count == 1)
                score -= 10;
        }
    }

    return score;
}

// UI

PyramidUI::PyramidUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidUI::setup_players() {

    auto create_player = [this](
        const std::string& label,
        char symbol) -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(
                    name, symbol);

            case bgf::PlayerType::AI:
                return std::make_shared<bgf::SmartAIPlayer>(
                    name, symbol, 5);

            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
PyramidUI::get_human_move(const bgf::Player<char>& player) {

    int x, y;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), enter row and column: ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 || y < 0 || y > 4) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter row (0-2) "
                  << "and column (0-4): ";
           }

    return bgf::Move<char>(x, y, player.get_symbol());
}