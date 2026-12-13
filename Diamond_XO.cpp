#include "Diamond_XO.h"
#include <sstream>
#include <cstdlib>
#include <iostream> 
using namespace std;


struct DiamondEndOfInput{};
static string read_input_line(){
    string line;
    if (!getline(cin >> ws, line)) {
        throw DiamondEndOfInput{};
    }
    return line;
}
DiamondBoard::DiamondBoard():Board<char>(size, size, blocked) {
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            if (abs(row - center) + abs(column - center) <= center) {
                board[row][column] = empty;
            }
        }
    }
}

bool DiamondBoard::has_line(char symbol, int length,
    int row_step, int column_step) const {
    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            int count = 0;

            for (int i = 0; i < length; ++i) {
                int next_row = row + i * row_step;
                int next_column = column + i * column_step;

                if (!in_bounds(next_row, next_column)) {
                    break;
                }
                if (board[next_row][next_column] != symbol) {
                    break;
                }
                ++count;
            }
            if (count == length) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::has_winning_lines(char symbol) const {
    int row_steps[4] = { 0, 1, 1, 1 };
    int column_steps[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < 4; ++i) {
        if (has_line(symbol, 3, row_steps[i], column_steps[i])) {
            for (int j = 0; j < 4; ++j) {
                if (i != j &&
                    has_line(symbol, 4, row_steps[j], column_steps[j])) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool DiamondBoard::can_place(int row, int column, char symbol) const {
    if (!in_bounds(row, column)) {
        return false;
    }
    if (board[row][column] != empty) {
        return false;
    }
    char current_symbol;
    if (n_moves % 2 == 0) {
        current_symbol = 'X';
    }
    else {
        current_symbol = 'O';
    }
    return symbol == current_symbol;
}

bool DiamondBoard::update_board(const Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();
    char symbol = move.get_symbol();

    if (move.has_origin() || has_winning_lines('X') || has_winning_lines('O')) {
        return false;
    }
    if (!can_place(row, column, symbol)) {
        return false;
    }

    board[row][column] = symbol;
    ++n_moves;
    return true;
}

bool DiamondBoard::is_win(const Player<char>& player) const {
    return has_winning_lines(player.get_symbol());
}

bool DiamondBoard::is_draw(const Player<char>&) const {
    return n_moves == playable_cells
        && !has_winning_lines('X') && !has_winning_lines('O');
}

vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    if (has_winning_lines('X') || has_winning_lines('O')) {
        return moves;
    }

    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            if (can_place(row, column, symbol)) {
                moves.emplace_back(row, column, symbol);
            }
        }
    }
    return moves;
}

void DiamondUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    cout << "\n    ";
    for (int column = 0; column < 7; ++column) {
        cout << " " << column << "  ";
    }
    cout << "\n";

    for (int row = 0; row < 7; ++row) {
        cout << row << "   ";
        for (int column = 0; column < 7; ++column) {
            if (matrix[row][column] == '#') {
                cout << "    ";
            }
            else {
                cout << "[" << matrix[row][column] << "] ";
            }
        }
        cout << "\n";
    }
    cout << "\n";
}

array<shared_ptr<Player<char>>, 2> DiamondUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;

    for (int index = 0; index < 2; ++index) {
        char symbol;
        string label;
        if (index == 0) {
            symbol = 'X';
            label = "Player 1 (X)";
        }
        else {
            symbol = 'O';
            label = "Player 2 (O)";
        }
        cout << "Enter " << label << " name: ";
        string name = read_input_line();

        while (true) {
            cout << label << " type (1 = Human, 2 = Random Computer): ";
            istringstream input(read_input_line());
            int choice = 0;
            string extra;

            if ((input >> choice) && !(input >> extra)) {
                if (choice == 1) {
                    players[index] = make_shared<Player<char>>(
                        name, symbol, PlayerType::HUMAN);
                    break;
                }
                if (choice == 2) {
                    players[index] = make_shared<RandomPlayer<char>>(name, symbol);
                    break;
                }
            }
            display_message("Enter 1 or 2.");
        }
    }
    return players;
}

optional<Move<char>> DiamondUI::get_human_move(const Player<char>& player) {
    cout << player.get_name() << " (" << player.get_symbol() << ")";
    cout << ", enter row and column (0-6): ";

    istringstream input(read_input_line());
    int row = 0;
    int column = 0;
    string extra;

    if (!(input >> row >> column) || (input >> extra)) {
        return nullopt;
    }
    return Move<char>(row, column, player.get_symbol());
}

void play_diamond() {
    auto ui = make_shared<DiamondUI>();
    auto board = make_shared<DiamondBoard>();

    ui->display_message("Diamond Tic-Tac-Toe");
    ui->display_message("Complete a line of 3 and a line of 4 in different directions to win.");

    try {
        auto players = ui->setup_players();
        GameEngine<char> game(board, players, ui);
        game.run();
    }
    catch (const DiamondEndOfInput&) {
        ui->display_message("Game ended: no more input.");
    }
}