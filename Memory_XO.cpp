#include "Memory_XO.h"
#include <iostream>
#include <limits>

namespace bgf {

MemoryBoard::MemoryBoard(char blank, char hidden)
    : Board<char>(3, 3, blank), blank_char(blank), hidden_char(hidden) {}

bool MemoryBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }
    if (sym == blank_char || sym == hidden_char || sym == '\0') {
        return false;
    }
    if (board[x][y] != blank_char) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::is_win(const Player<char>& player) const {
   char sym = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) {
            return true;
        }
        if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym) {
            return true;
        }
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }
    return false;

}

bool MemoryBoard::is_lose(const Player<char>& player) const {
    char opp = (player.get_symbol()=='X')?'O':'X';

    for (int i = 0; i < 3; ++i) {
        if (board[i][0]== opp && board[i][1] == opp && board[i][2] == opp) {
            return true;
        }

        if (board[0][i]== opp && board[1][i] == opp && board[2][i] == opp) {
            return true;
        }
    }
        if (board[0][0]== opp && board[1][1] == opp && board[2][2] == opp) {
            return true;
        }
        if (board[0][2]== opp && board[1][1] == opp && board[2][0] == opp) {
            return true;
        }


    return false;
}

bool MemoryBoard::is_draw(const Player<char>& player) const {
    return(n_moves == 9 && !is_win(player) && !is_lose(player));

}

std::vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == blank_char) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display(rows, std::vector<char>(columns, blank_char));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != blank_char) {
                display[i][j] = hidden_char;
            }
        }
    }
    return display;
}

MemoryUI::MemoryUI(int width) : ConsoleUI<char>(width) {}

std::array<std::shared_ptr<Player<char>>, 2> MemoryUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const std::array<char, 2> symbols = {'X', 'O'};
    const std::array<std::string, 2> labels = {"Player 1 (X)", "Player 2 (O)"};

    for (int i = 0; i < 2; ++i) {
        std::string name = prompt_player_name(labels[i]);
        if (name.empty()) {
            name = labels[i];
        }
        PlayerType type = prompt_player_type(labels[i]);

        if (type == PlayerType::RANDOM) {
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<Move<char>> MemoryUI::get_human_move(const Player<char>& player) {
    int x = -1;
    int y = -1;

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return Move<char>(x, y, player.get_symbol());
}

} // namespace bgf
