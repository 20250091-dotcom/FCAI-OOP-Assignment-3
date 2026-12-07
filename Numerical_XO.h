#pragma once
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class NumericalBoard: public Board<int> {
private:
    static constexpr int size= 3;
    static constexpr int empty = 0;
    static constexpr int first_number = 1;
    static constexpr int last_number= 9;
    array<bool, last_number + 1> number_used{};
    bool can_place(int row, int column, int number) const;
    bool has_winning_line() const;
 
public:
    NumericalBoard();
    bool update_board(const Move<int>& move) override;
    bool is_win(const Player<int>& player) const override;
    bool is_draw(const Player<int>& player) const override;
    vector<Move<int>> get_valid_moves(int player_symbol) const override;

};

class NumericalUI: public ConsoleUI<int> {
public:
    array<shared_ptr<Player<int>>, 2> setup_players() override;
    optional<Move<int>> get_human_move(const Player<int>& player) override;
};
void play_numerical();
