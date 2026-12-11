#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

namespace bgf {
    class WordBoard : public Board<char> {
    private:
        char blank_char;
        std::unordered_set<std::string>dictionary;

        void load_dictionary(const std::string& filename);
        bool is_valid_word(const std::string& word) const;

    public:
        explicit WordBoard(char blank = ' ', const std::string& dict_file = "dic.txt");

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char> &player) const override;
        bool is_lose(const Player<char> &player) const override;
        bool is_draw(const Player<char> &player) const override;

        std::vector<Move<char>> get_valid_moves(char symbol) const override;
    };

    class WordUI : public ConsoleUI<char> {
    public:
        explicit WordUI(int width = 3);

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char> &player) override;


    };

}
