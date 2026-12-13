//
// Created by israa on 13/12/2026.
//

#include "FourByFour.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include "SmartAI_Player.h"

namespace {
    constexpr int BOARD_SIZE = 4;
    constexpr char BLANK=' ';
}

// board
FourByFourBoard::FourByFourBoard()
    :bgf::Board<char>(BOARD_SIZE, BOARD_SIZE, BLANK) {

    board[0][0]='O';
    board[0][1]='X';
    board[0][2]='O';
    board[0][3]='X';

    board[3][0]='X';
    board[3][1]='O';
    board[3][2]='X';
    board[3][3]='O';
}

// update board

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
        if (!move.has_origin()) {
            return false;
        }

        int to_x= move.get_x();
        int to_y= move.get_y();

        int from_x= move.get_from_x().value();
        int from_y= move.get_from_y().value();

        char symbol= move.get_symbol();

        if (!in_bounds(from_x,from_y) || !in_bounds(to_x,to_y)) {
            return false;
        }

        if (board[from_x][from_y]!=symbol || board[to_x][to_y]!=BLANK) {
            return false;
        }

        int distance= std::abs(from_x-to_x)+std::abs(from_y-to_y);
        if (distance!=1) {
            return false;
        }

        board[from_x][from_y]=BLANK;
        board[to_x][to_y]=symbol;
        n_moves++;
        return true;
    }

// undo

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) {
        return false;
    }
        int to_x= move.get_x();
        int to_y= move.get_y();
        int from_x= move.get_from_x().value();
        int from_y= move.get_from_y().value();
        char symbol= move.get_symbol();

        if (!in_bounds(from_x,from_y) || !in_bounds(to_x,to_y)) {
            return false;
        }
        if (board[from_x][from_y]!=BLANK || board[to_x][to_y]!=symbol) {
            return false;
        }

        board[to_x][to_y]=BLANK;
        board[from_x][from_y]=symbol;
        if (n_moves >0) {
            n_moves--;
        }
        return true;
}

// check_three_in_a_row

bool FourByFourBoard::check_three_in_a_row(char symbol) const {
    const int dx[]= {0,1,1,1};
    const int dy[]= {1,0,1,-1};

    for (int i=0;i<BOARD_SIZE;i++) {
        for (int j=0;j<BOARD_SIZE;j++) {
            for (int d=0;d<4;d++) {
                int end_x=i+2*dx[d];
                int end_y=j+2*dy[d];

                if (!in_bounds(end_x,end_y)) {
                    continue;
                }

                if (board[i][j]==symbol && board[i+dx[d]][j+dy[d]]==symbol&& board[end_x][end_y]==symbol) {
                    return true;
                }
            }
        }
    }
        return false;
}

// win , lose , draw

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
        return check_three_in_a_row(player.get_symbol());
    }

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
        (void)player;
        return false;
    }

bool FourByFourBoard::is_lose(const bgf::Player<char>& player) const {
        (void)player;
        return false;
    }

// clone

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
        return std::make_unique<FourByFourBoard>(*this);
    }

// valid moves

std::vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const {

        std::vector<bgf::Move<char>> moves;

        const int dx[] = {-1, 1, 0, 0};
        const int dy[] = {0, 0, -1, 1};

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {

                if (board[i][j] != symbol) {
                    continue;
                }

                for (int d = 0; d < 4; d++) {

                    int new_x = i + dx[d];
                    int new_y = j + dy[d];

                    if (in_bounds(new_x, new_y) &&
                        board[new_x][new_y] == BLANK) {

                        moves.emplace_back(new_x, new_y, symbol, i, j);
                        }
                }
            }
        }

        return moves;
    }
// Evaluate Board

int FourByFourBoard::evaluate_board(char ai_symbol, char human_symbol) const {

    if (check_three_in_a_row(ai_symbol)) {
        return 100;
    }

    if (check_three_in_a_row(human_symbol)) {
        return -100;
    }

    int score = 0;

    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {

            for (int d = 0; d < 4; d++) {

                int end_x = i + 2 * dx[d];
                int end_y = j + 2 * dy[d];

                if (!in_bounds(end_x, end_y)) {
                    continue;
                }

                int ai_count = 0;
                int human_count = 0;

                for (int k = 0; k < 3; k++) {

                    char cell = board[i + k * dx[d]][j + k * dy[d]];

                    if (cell == ai_symbol) {
                        ai_count++;
                    }
                    else if (cell == human_symbol) {
                        human_count++;
                    }
                }

                if (human_count == 0) {
                    score += ai_count * 10;
                }

                if (ai_count == 0) {
                    score -= human_count * 10;
                }
            }
        }
    }

    return score;
}

// UI

FourByFourUI::FourByFourUI()
    : bgf::ConsoleUI<char>(3) {
}

// players


std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    char symbols[] = {'X', 'O'};

    for (int i = 0; i < 2; i++) {

        std::string name = prompt_player_name(
            i == 0 ? "Player 1 (X)" : "Player 2 (O)"
        );

        bgf::PlayerType type = prompt_player_type(name);

        if (type == bgf::PlayerType::AI) {

            players[i] = std::make_shared<bgf::SmartAIPlayer>(
                name, symbols[i], 5
            );
        }
        else if (type == bgf::PlayerType::RANDOM) {

            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbols[i]
            );
        }
        else {

            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbols[i], bgf::PlayerType::HUMAN
            );
        }
    }

    return players;
}


// human moves

std::optional<bgf::Move<char>>
FourByFourUI::get_human_move(const bgf::Player<char>& player) {

    int from_x, from_y;
    int to_x, to_y;

    std::cout << player.get_name() << " (" << player.get_symbol() << ")\n";

    std::cout << "Enter the row and column of the token you want to move: ";

    while (!(std::cin >> from_x >> from_y)) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter row and column again: ";
    }

    std::cout << "Enter the destination row and column: ";

    while (!(std::cin >> to_x >> to_y)) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter row and column again: ";
    }

    if (from_x < 0 || from_x >= BOARD_SIZE ||
        from_y < 0 || from_y >= BOARD_SIZE ||
        to_x < 0 || to_x >= BOARD_SIZE ||
        to_y < 0 || to_y >= BOARD_SIZE) {

        return std::nullopt;
        }

    return bgf::Move<char>(
        to_x, to_y, player.get_symbol(), from_x, from_y
    );
}