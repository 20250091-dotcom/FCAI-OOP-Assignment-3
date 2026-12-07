#include"Numerical_XO.h" 
#include <iostream> 
#include<sstream> 
using namespace std; 
using namespace bgf; 

namespace {
    const int odd_player = 1;
    const int even_player = 2;
    const int winning_sum = 15;
    struct EndOfInput {};

    string read_input_line() {
        string line;
        if (!getline(cin >> ws, line)) {
            throw EndOfInput{};
        }
        return line;
    }

    bool is_winning_line(int first, int second, int third) {
        return first != 0 && second != 0 && third != 0
            && first + second + third == winning_sum;
    }
}
NumericalBoard::NumericalBoard() : Board<int>(size, size, empty){}

bool NumericalBoard::can_place(int row, int column, int number) const{
    if (!in_bounds(row, column)) {
        return false;
    }
    if (board[row][column] != empty) {
        return false;
    }
    if (number < first_number || number > last_number) {
        return false;
    }
    if (number_used[number]) {
        return false;
    }
    if (n_moves % 2 == 0) {
        return number % 2 == 1; 
    }
    return number % 2 == 0; 
}

bool NumericalBoard::update_board(const Move<int>& move) {
    const int row = move.get_x();
    const int column = move.get_y();
    const int number = move.get_symbol();

    if (move.has_origin() || !can_place(row, column, number) || has_winning_line()) {
        return false;
    }
    board[row][column] = number;
    number_used[number] = true;
    ++n_moves;
    return true;
}
bool NumericalBoard::has_winning_line() const {
    for (int index = 0; index < size; ++index) {
        if (is_winning_line(board[index][0], board[index][1], board[index][2])
            || is_winning_line(board[0][index], board[1][index], board[2][index])) {
            return true;
        }
    }
    return is_winning_line(board[0][0], board[1][1], board[2][2])
        || is_winning_line(board[0][2], board[1][1], board[2][0]);
}
bool NumericalBoard::is_win(const Player<int>&) const {
    return has_winning_line();
}
bool NumericalBoard::is_draw(const Player<int>&) const {
    return n_moves == size * size && !has_winning_line();
} 

vector<Move<int>> NumericalBoard::get_valid_moves(int player_symbol) const {
    vector<Move<int>> moves;

    int current_player;
    if (n_moves % 2 == 0) {
        current_player = odd_player;
    }
    else {
        current_player = even_player;
    }

    if (player_symbol != current_player) {
        return moves;
    }
    if (has_winning_line()) {
        return moves;
    }

    for (int row = 0; row < size; ++row) {
        for (int column = 0; column < size; ++column) {
            for (int number = first_number; number <= last_number; ++number) {
                if (can_place(row, column, number)) {
                    moves.emplace_back(row, column, number);
                }
            }
        }
    }
    return moves;
}
array<shared_ptr<Player<int>>, 2> NumericalUI::setup_players() {
    array<shared_ptr<Player<int>>, 2> players;
    for (int index = 0; index < 2; ++index) {
        string label;
        int symbol; 


        if (index == 0) {
            label = "Player 1 (odd)";
            symbol = odd_player;
        }
        else {
            label = "Player 2 (even)";
            symbol = even_player;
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
                    players[index] = make_shared<Player<int>>(
                        name, symbol, PlayerType::HUMAN);
                    break;
               }
                if (choice == 2) {
                    players[index] = make_shared<RandomPlayer<int>>(name, symbol);
                    break;
               }
          }
            display_message("Enter 1 or 2.");
        }
 }
    return players;
} 

optional<Move<int>> NumericalUI::get_human_move(const Player<int>& player) {
    string numbers;
    switch (player.get_symbol()) {
    case odd_player:
        numbers = "1, 3, 5, 7, 9";
        break;
    default:
        numbers = "2, 4, 6, 8";
    }
    cout << player.get_name() << " (" << numbers << ")";
    cout << ", enter row, column and number (rows and columns 0-2): ";
    istringstream input(read_input_line());
    int row = 0;
    int column = 0;
    int number = 0;
    string extra;
    if (!(input >> row >> column >> number) || (input >> extra)) {
        return nullopt;
    }
    return Move<int>(row, column, number);
}

void play_numerical() {
    auto ui = make_shared<NumericalUI>();
    auto board = make_shared<NumericalBoard>();
    ui->display_message("Numerical Tic-Tac-Toe");
    ui->display_message("Complete a line of three numbers that adds up to 15. 0 means empty.");

    try {
        auto players = ui->setup_players();
        GameEngine<int> game(board, players, ui);
        game.run();
    }
    catch (const EndOfInput&) {
        ui->display_message("Game ended: no more input.");
    }
}

