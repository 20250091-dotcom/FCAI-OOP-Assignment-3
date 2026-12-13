#include "Misere_XO.h"
#include <sstream>
#include<iostream> 
using namespace std;  


struct MisereEndOfInput {};
static string read_input_line() {
    string line;
    if (!getline(cin >> ws, line)) {
        throw MisereEndOfInput{};
    }
    return line;
}

MisereBoard::MisereBoard() : Board<char>(size, size, empty) {}
bool MisereBoard::has_line(char symbol) const {
    for (int i = 0; i < size; ++i) {
        if (board[i][0] == symbol && board[i][1] == symbol
            && board[i][2] == symbol) {
            return true;
        }
        if (board[0][i] == symbol && board[1][i] == symbol
            && board[2][i] == symbol) {
            return true;
        }
    }
    if (board[0][0] == symbol && board[1][1] == symbol
        && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol
        && board[2][0] == symbol) {
        return true;
    }

    return false;
}

bool MisereBoard::can_place(int row, int column, char symbol) const {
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

bool MisereBoard::update_board(const Move<char>& move) {
    int row = move.get_x();
    int column = move.get_y();
    char symbol = move.get_symbol();

    if (move.has_origin() || has_line('X') || has_line('O')) {
        return false;
    }
    if (!can_place(row, column, symbol)) {
        return false;
    }
    board[row][column] = symbol;
    ++n_moves;
    return true;
}

bool MisereBoard::is_win(const Player<char>&) const {
    return false;
}

bool MisereBoard::is_lose(const Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool MisereBoard::is_draw(const Player<char>&) const {
    return n_moves == size * size && !has_line('X') && !has_line('O');
}

vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    if (has_line('X') || has_line('O')) {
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

array<shared_ptr<Player<char>>, 2> MisereUI::setup_players() {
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

optional<Move<char>> MisereUI::get_human_move(const Player<char>& player) {
    cout << player.get_name() << " (" << player.get_symbol() << ")";
    cout << ", enter row and column (0-2): ";
    istringstream input(read_input_line());
    int row = 0;
    int column = 0;
    string extra;

    if (!(input >> row >> column) || (input >> extra)) {
        return nullopt;
    }
    return Move<char>(row, column, player.get_symbol());
}

void play_misere() {
    auto ui = make_shared<MisereUI>();
    auto board = make_shared<MisereBoard>();
    ui->display_message("Misere Tic-Tac-Toe");
    ui->display_message("Complete three of your own marks in a line and you lose.");

    try {
        auto players = ui->setup_players();
        GameEngine<char> game(board, players, ui);
        game.run();
    }
    catch (const MisereEndOfInput&) {
        ui->display_message("Game ended: no more input.");
    }
}
