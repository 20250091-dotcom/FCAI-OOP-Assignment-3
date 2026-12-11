#include "Word_XO.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

namespace bgf {

    WordBoard::WordBoard(char blank, const std::string &dict_file):Board(3, 3, blank), blank_char(blank){
        load_dictionary(dict_file);
    }

    void WordBoard::load_dictionary(const std::string& filename) {
        std::ifstream file(filename);
        std::string word;
        while (file >> word) {
            for (char& c : word) {
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }

            if (word.size() ==3) {
                dictionary.insert(word);
            }
        }
        std::cout<<"[loaded words:" << dictionary.size()<<"]"<<std::endl;
    }

    bool WordBoard::is_valid_word(const std::string &word) const {
        return dictionary.find(word) != dictionary.end();
    }

    bool WordBoard::update_board(const Move<char> &move) {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y)) {
            return false;
        }
        unsigned char u_sym = static_cast<unsigned char>(sym);
        if (!std::isalpha(u_sym)) {
            return false;
        }
        if (board[x][y]!=blank_char) {
            return false;
        }
        board[x][y] = static_cast<char>(std::toupper(u_sym));
        ++n_moves;
        return true;
    }

    bool WordBoard::is_win(const Player<char> &player) const {
        (void)player;

        auto check_line = [&] (char a, char b, char c)->bool {
            if (a==blank_char||b==blank_char||c==blank_char) {
                return false;

            }
            std::string word ={a, b, c};
            return is_valid_word(word);

        };

        for (int i = 0; i < 3; ++i) {
            if (check_line(board[i][0], board[i][1], board[i][2])) {
                return true;
            }
            if (check_line(board[0][i], board[1][i], board[2][i])) {
                return true;
            }

        }

        if (check_line(board[0][0], board[1][1], board[2][2])) {
            return true;
        }

        if (check_line(board[0][2], board[1][1], board[2][0])) {
            return true;
        }

        return false;
    }

    bool WordBoard::is_lose(const Player<char>& player) const {
        (void)player;
        return false;
    }

    bool WordBoard::is_draw(const Player<char> &player) const {
        return n_moves >=9 && !is_win(player);
    }

    std::vector<Move<char> > WordBoard::get_valid_moves(char symbol) const {
        (void)symbol;
        std::vector<Move<char>> moves;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == blank_char) {
                    for (char c = 'A';c<='Z';++c) {
                        moves.emplace_back(i, j, c);
                    }
                }

            }
        }
        return moves;
    }
    WordUI::WordUI(int width) : ConsoleUI<char>(width){}

    std::array<std::shared_ptr<Player<char>>, 2> WordUI::setup_players() {
        std::array<std::shared_ptr<Player<char>>, 2> players;
        const std::array<char, 2> symbols = {'1', '2'};
        const std::array<std::string, 2> labels = {"Player 1", "Player 2"};

        for (int i = 0; i < 2; ++i) {
            std::string name = prompt_player_name(labels[i]);
            if (name.empty()) {
                name=labels[i];
            }
            PlayerType type = prompt_player_type(labels[i]);

            if (type==PlayerType::RANDOM) {
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            }
            else {
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);

            }
        }
        return players;
    }

    std::optional<Move<char>> WordUI::get_human_move(const Player<char> &player) {
        int x =-1;
        int y =-1;
        char ch = '\0';

        std::cout<<player.get_symbol()<<", enter row, col (0 to 2) and letter (A-Z) : ";

        if (!(std::cin>>x>>y>>ch)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        unsigned char u_ch = static_cast<unsigned char>(ch);

        if (!std::isalpha(u_ch)) {
            return std::nullopt;
        }

        char upper_ch = static_cast<char>(std::toupper(u_ch));
        return Move<char>(x, y, upper_ch);

    }


}