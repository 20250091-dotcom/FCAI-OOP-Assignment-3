#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace bgf {

    class MemoryBoard : public Board<char> {
    private:
        char blank_char;
        char hidden_char;

    public:
        explicit MemoryBoard(char blank = ' ', char hidden = '?');

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_lose(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
        std::vector<std::vector<char>> get_display_matrix() const override;
    };

    class MemoryUI : public ConsoleUI<char> {
    public:
        explicit MemoryUI(int width = 3);

        std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
        std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };

} // namespace bgf
