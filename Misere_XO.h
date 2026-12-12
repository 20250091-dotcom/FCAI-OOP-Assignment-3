#pragma once
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;
 
class MisereBoard:public Board<char> {
private:
    static constexpr int size= 3;
    static constexpr char empty= ' ';
    bool has_line(char symbol) const;
    bool can_place(int row, int column, char symbol) const;
public:
    MisereBoard();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};
class MisereUI : public ConsoleUI<char> {
public:
    array<shared_ptr<Player<char>>,2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};
void play_misere();
