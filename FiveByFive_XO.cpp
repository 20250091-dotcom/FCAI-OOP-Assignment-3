#include "FiveByFive_XO.h"
#include <iostream>
#include <limits>

namespace bgf {
    FiveByFiveBoard::FiveByFiveBoard(char blank):Board(5, 5, blank), blank_char(blank) {
    }
    bool FiveByFiveBoard::update_board(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y)) {
            return false;
        }
        if (sym == blank_char || sym == '\0' ) {
            return false;
        }
        if (board[x][y] != blank_char) {
            return false;
        }

        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    int FiveByFiveBoard::count_three_in_row(char sym) const {
        int count = 0;


        //horizontal
        for (int i = 0; i <5; ++i) {
            for (int j = 0; j <= 2; ++j) {
                if (board[i][j] == sym && board[i][j+1]== sym && board[i][j+2] == sym ) {
                    ++count;
                }
            }
        }

        //vertical
        for (int i = 0; i <= 2; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (board[i][j] == sym && board[i+1][j]== sym && board[i+2][j] == sym ) {
                    ++count;
                }
            }
        }

        //el main diagonal
        for (int i = 0; i <= 2; ++i) {
            for (int j = 0; j <= 2; ++j) {
                if (board[i][j] == sym && board[i+1][j+1]== sym && board[i+2][j+2] == sym ) {
                    ++count;
                }
            }
        }

        //el anti diagonal
        for (int i = 0; i <= 2; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (board[i][j] == sym && board[i+1][j-1]== sym && board[i+2][j-2] == sym ) {
                    ++count;
                }
            }
        }
    return count;

    }

    bool FiveByFiveBoard::is_win(const Player<char>& player) const {
        if (n_moves<24)return false;

        char sym = player.get_symbol();
        char opp = (sym == 'X')? 'O' : 'X';

        return count_three_in_row(sym) > count_three_in_row(opp);
    }

    bool FiveByFiveBoard::is_lose(const Player<char> &player) const {
        if (n_moves<24) return false;

        char sym = player.get_symbol();
        char opp = (sym == 'X')? 'O' : 'X';

        return count_three_in_row(sym) < count_three_in_row(opp);
    }

    bool FiveByFiveBoard::is_draw(const Player<char> &player) const {
        if (n_moves<24) return false;

        char sym = player.get_symbol();
        char opp = (sym == 'X')? 'O' : 'X';

        return count_three_in_row(sym) == count_three_in_row(opp);
    }

    std::vector<Move<char> > FiveByFiveBoard::get_valid_moves(char symbol) const {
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

    FiveByFiveUI::FiveByFiveUI(int width) : ConsoleUI<char>(width) {}

    std::array<std::shared_ptr<Player<char>>, 2> FiveByFiveUI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        const std::array<char, 2> symbols = {'X', 'O'};
        const std::array<std::string, 2> labels = {"player 1 (X)", "player 2 (O)"};

        for (int i = 0; i < 2; ++i) {
            std::string name = prompt_player_name(labels[i]);
            if (name.empty()) {
                name = labels[i];
            }
            PlayerType type = prompt_player_type(labels[i]);

            if (type == PlayerType::RANDOM) {
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);

            }
            else {
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);

            }
        }
        return players;

    }
    std::optional<Move<char> > FiveByFiveUI::get_human_move(const Player<char> &player) {
        int x = -1 ;
        int y = -1 ;

        std::cout << player.get_name() << "(" << player.get_symbol() << "), enter row and column (0 to 4):";

        if (!(std::cin >> x>> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return Move<char>(x, y, player.get_symbol());

    }








}