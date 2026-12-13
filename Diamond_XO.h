#pragma once
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class DiamondBoard : public Board<char> {
private:
    static constexpr int size = 7;
    static constexpr int center = 3;
    static constexpr int playable_cells = 25;
    static constexpr char empty = ' ';
    static constexpr char blocked = '#';
    bool has_line(char symbol, int length, int row_step, int column_step) const;
    bool has_winning_lines(char symbol) const;
    bool can_place(int row, int column, char symbol) const;

public:
    DiamondBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class DiamondUI : public ConsoleUI<char> {
public:
    void display_board_matrix(const vector<vector<char>>& matrix) const override;
    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

void play_diamond();

