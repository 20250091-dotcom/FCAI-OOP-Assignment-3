#include "GameSession.h"

#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "FourInARow_Game.h"
#include "FiveByFive_XO.h"
#include "Word_XO.h"
#include "Misere_XO.h"
#include "Diamond_XO.h"
#include "FourByFour.h"
#include "Pyramid_XO.h"
#include "Numerical_XO.h"
#include "Infinity_XO.h"
#include "Memory_XO.h"

#include <cctype>
#include <set>

namespace {

GuiPlayerType fromBgfType(bgf::PlayerType t) {
    return (t == bgf::PlayerType::RANDOM) ? GuiPlayerType::RANDOM : GuiPlayerType::HUMAN;
}

GuiGameStatus fromBgfStatus(bgf::GameStatus s) {
    switch (s) {
        case bgf::GameStatus::WIN:  return GuiGameStatus::WIN;
        case bgf::GameStatus::LOSE: return GuiGameStatus::LOSE;
        case bgf::GameStatus::DRAW: return GuiGameStatus::DRAW;
        case bgf::GameStatus::IN_PROGRESS:
        default:                    return GuiGameStatus::IN_PROGRESS;
    }
}

class CharGameSession final : public GameSession {
private:
    GameId id_;
    std::shared_ptr<bgf::Board<char>> board_;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players_;
    bgf::GameEngine<char> engine_;
    char blankChar_;
    char blockedChar_;

public:
    CharGameSession(
        GameId id,
        std::shared_ptr<bgf::Board<char>> board,
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players,
        char blankChar,
        char blockedChar = '\0'
    )
        : id_(id),
          board_(std::move(board)),
          players_(std::move(players)),
          engine_(board_, players_, nullptr),
          blankChar_(blankChar),
          blockedChar_(blockedChar) {}

    GameId gameId() const override { return id_; }
    int rows() const override { return board_->get_rows(); }
    int cols() const override { return board_->get_columns(); }

    std::vector<std::vector<std::string>> displayMatrix(bool revealAll) const override {
        const auto& mat = revealAll ? board_->get_board_matrix() : board_->get_display_matrix();
        std::vector<std::vector<std::string>> out(rows(), std::vector<std::string>(cols()));
        for (int r = 0; r < rows(); ++r) {
            for (int c = 0; c < cols(); ++c) {
                char ch = mat[r][c];
                if (ch == blankChar_ || ch == '\0') {
                    out[r][c] = "";
                } else {
                    out[r][c] = std::string(1, ch);
                }
            }
        }
        return out;
    }

    bool isPlayableCell(int r, int c) const override {
        if (!board_->in_bounds(r, c)) return false;
        if (id_ == GameId::DIAMOND_XO) {
            return board_->get_cell(r, c) != '#';
        }
        if (id_ == GameId::PYRAMID_XO) {
            return (r == 0 && c == 2) ||
                   (r == 1 && c >= 1 && c <= 3) ||
                   (r == 2 && c >= 0 && c <= 4);
        }
        return true;
    }

    bool isCellEmpty(int r, int c) const override {
        if (!isPlayableCell(r, c)) return false;
        return board_->get_cell(r, c) == blankChar_;
    }

    std::string cellOwnerTag(int r, int c) const override {
        if (!board_->in_bounds(r, c)) return "";
        char ch = board_->get_cell(r, c);
        if (ch == blankChar_ || ch == blockedChar_ || ch == '\0') return "";
        if (id_ == GameId::MEMORY_XO && status() == GuiGameStatus::IN_PROGRESS) {
            return "MEM";
        }
        if (id_ == GameId::WORD_XO) {
            return "WORD";
        }
        if (ch == players_[0]->get_symbol()) return "P1";
        if (ch == players_[1]->get_symbol()) return "P2";
        return "";
    }

    int currentTurnIndex() const override {
        return (&engine_.get_current_player() == players_[0].get()) ? 0 : 1;
    }

    std::string currentPlayerName() const override {
        return engine_.get_current_player().get_name();
    }

    std::string currentPlayerSymbolText() const override {
        if (id_ == GameId::WORD_XO) {
            return std::string("Player ") + engine_.get_current_player().get_symbol();
        }
        return std::string(1, engine_.get_current_player().get_symbol());
    }

    GuiPlayerType currentPlayerType() const override {
        return fromBgfType(engine_.get_current_player().get_type());
    }

    std::string playerName(int idx) const override {
        return players_[idx]->get_name();
    }

    GuiPlayerType playerType(int idx) const override {
        return fromBgfType(players_[idx]->get_type());
    }

    std::string playerSymbolText(int idx) const override {
        if (id_ == GameId::WORD_XO) {
            return std::string("P") + players_[idx]->get_symbol();
        }
        return std::string(1, players_[idx]->get_symbol());
    }

    int moveCount() const override { return board_->get_n_moves(); }
    GuiGameStatus status() const override { return fromBgfStatus(engine_.get_status()); }
    std::string statusMessage() const override { return engine_.get_status_message(); }

    bool submitStandardMove(int r, int c) override {
        char sym = engine_.get_current_player().get_symbol();
        return engine_.submit_move(bgf::Move<char>(r, c, sym));
    }

    bool submitWordMove(int r, int c, char letter) override {
        char up = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
        return engine_.submit_move(bgf::Move<char>(r, c, up));
    }

    bool submitNumericMove(int, int, int) override { return false; }

    bool submitPieceMove(int fromR, int fromC, int toR, int toC) override {
        char sym = engine_.get_current_player().get_symbol();
        return engine_.submit_move(bgf::Move<char>(toR, toC, sym, fromR, fromC));
    }

    bool stepAI() override { return engine_.step_ai(); }

    std::pair<int, int> susScores() const override {
        if (auto* sus = dynamic_cast<const bgf::SUSBoard*>(board_.get())) {
            return {sus->get_score('S'), sus->get_score('U')};
        }
        return {0, 0};
    }
};

class NumericGameSession final : public GameSession {
private:
    std::shared_ptr<NumericalBoard> board_;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players_;
    bgf::GameEngine<int> engine_;

public:
    NumericGameSession(
        std::shared_ptr<NumericalBoard> board,
        std::array<std::shared_ptr<bgf::Player<int>>, 2> players
    )
        : board_(std::move(board)),
          players_(std::move(players)),
          engine_(board_, players_, nullptr) {}

    GameId gameId() const override { return GameId::NUMERICAL_XO; }
    int rows() const override { return board_->get_rows(); }
    int cols() const override { return board_->get_columns(); }

    std::vector<std::vector<std::string>> displayMatrix(bool) const override {
        const auto& mat = board_->get_board_matrix();
        std::vector<std::vector<std::string>> out(rows(), std::vector<std::string>(cols()));
        for (int r = 0; r < rows(); ++r) {
            for (int c = 0; c < cols(); ++c) {
                if (mat[r][c] != 0) {
                    out[r][c] = std::to_string(mat[r][c]);
                }
            }
        }
        return out;
    }

    bool isPlayableCell(int r, int c) const override { return board_->in_bounds(r, c); }
    bool isCellEmpty(int r, int c) const override {
        return board_->in_bounds(r, c) && board_->get_cell(r, c) == 0;
    }

    std::string cellOwnerTag(int r, int c) const override {
        if (!board_->in_bounds(r, c)) return "";
        int val = board_->get_cell(r, c);
        if (val == 0) return "";
        return (val % 2 == 1) ? "P1" : "P2";
    }

    int currentTurnIndex() const override {
        return (&engine_.get_current_player() == players_[0].get()) ? 0 : 1;
    }

    std::string currentPlayerName() const override {
        return engine_.get_current_player().get_name();
    }

    std::string currentPlayerSymbolText() const override {
        return (currentTurnIndex() == 0) ? "Odd (1,3,5,7,9)" : "Even (2,4,6,8)";
    }

    GuiPlayerType currentPlayerType() const override {
        return fromBgfType(engine_.get_current_player().get_type());
    }

    std::string playerName(int idx) const override { return players_[idx]->get_name(); }
    GuiPlayerType playerType(int idx) const override {
        return fromBgfType(players_[idx]->get_type());
    }
    std::string playerSymbolText(int idx) const override {
        return (idx == 0) ? "Odd" : "Even";
    }

    int moveCount() const override { return board_->get_n_moves(); }
    GuiGameStatus status() const override { return fromBgfStatus(engine_.get_status()); }
    std::string statusMessage() const override { return engine_.get_status_message(); }

    bool submitStandardMove(int, int) override { return false; }
    bool submitWordMove(int, int, char) override { return false; }

    bool submitNumericMove(int r, int c, int number) override {
        return engine_.submit_move(bgf::Move<int>(r, c, number));
    }

    bool submitPieceMove(int, int, int, int) override { return false; }
    bool stepAI() override { return engine_.step_ai(); }

    std::vector<int> availableNumbersForCurrentPlayer() const override {
        std::set<int> used;
        const auto& mat = board_->get_board_matrix();
        for (const auto& row : mat) {
            for (int v : row) {
                if (v != 0) used.insert(v);
            }
        }
        std::vector<int> avail;
        int start = (currentTurnIndex() == 0) ? 1 : 2;
        for (int n = start; n <= 9; n += 2) {
            if (used.find(n) == used.end()) {
                avail.push_back(n);
            }
        }
        return avail;
    }
};

std::shared_ptr<bgf::Player<char>> makeCharPlayer(const PlayerConfig& cfg, char symbol) {
    if (cfg.type == GuiPlayerType::RANDOM) {
        return std::make_shared<bgf::RandomPlayer<char>>(cfg.name, symbol);
    }
    return std::make_shared<bgf::Player<char>>(cfg.name, symbol, bgf::PlayerType::HUMAN);
}

std::shared_ptr<bgf::Player<int>> makeIntPlayer(const PlayerConfig& cfg, int symbol) {
    if (cfg.type == GuiPlayerType::RANDOM) {
        return std::make_shared<bgf::RandomPlayer<int>>(cfg.name, symbol);
    }
    return std::make_shared<bgf::Player<int>>(cfg.name, symbol, bgf::PlayerType::HUMAN);
}

} // namespace

const std::vector<GameMetadata>& getAllGameMetadata() {
    static const std::vector<GameMetadata> games = {
        {GameId::SUS, "SUS", "3x3 • S-U-S Sequence Duel",
         "Place 'S' and 'U' on a 3x3 grid. Score points by forming S-U-S sequences horizontally, vertically, or diagonally.",
         "3x3 • Score", "Player 1 (S)", "Player 2 (U)",
         false, false, false, false, false},
        {GameId::FOUR_IN_A_ROW, "Four-in-a-Row", "6x7 • Gravity Column Drop",
         "Drop your mark into any column (0-6). Connect 4 of your marks in a row, column, or diagonal to win.",
         "6x7 • Connect 4", "Player 1 (X)", "Player 2 (O)",
         false, false, false, true, false},
        {GameId::FIVE_BY_FIVE, "5x5 Tic-Tac-Toe", "5x5 • Most 3-in-a-Row Wins",
         "Play 24 moves on a 5x5 board. Whoever has the most 3-in-a-row sequences when 24 cells are filled wins!",
         "5x5 • Score", "Player 1 (X)", "Player 2 (O)",
         false, false, false, false, false},
        {GameId::WORD_XO, "Word Tic-Tac-Toe", "3x3 • Dictionary Word Builder",
         "Select a letter (A-Z) and place it on the 3x3 board. The first player to form a valid 3-letter English word wins!",
         "3x3 • Words", "Player 1", "Player 2",
         false, true, false, false, false},
        {GameId::MISERE_XO, "Misere Tic-Tac-Toe", "3x3 • Reverse Rules",
         "Avoid making 3 of your own marks in a row! Completing a line of 3 loses the game immediately.",
         "3x3 • Reverse", "Player 1 (X)", "Player 2 (O)",
         false, false, false, false, false},
        {GameId::DIAMOND_XO, "Diamond Tic-Tac-Toe", "7x7 Diamond • Dual Line Win",
         "Complete BOTH a line of 3 AND a line of 4 in different directions on the 25-cell diamond board to win.",
         "Diamond • 25 Cells", "Player 1 (X)", "Player 2 (O)",
         false, false, false, false, false},
        {GameId::FOUR_BY_FOUR, "4x4 Tic-Tac-Toe", "4x4 • Tactical Piece Movement",
         "Click one of your tokens, then click an adjacent empty cell to move it. Align 3 tokens in a row to win!",
         "4x4 • Moving", "Player 1 (X)", "Player 2 (O)",
         false, false, true, false, false},
        {GameId::PYRAMID_XO, "Pyramid Tic-Tac-Toe", "3x5 Pyramid • 9 Playable Cells",
         "Battle across a 3-level pyramid. Form 3 in a row horizontally, vertically, or diagonally to win.",
         "Pyramid • 3x5", "Player 1 (X)", "Player 2 (O)",
         false, false, false, false, false},
        {GameId::NUMERICAL_XO, "Numerical Tic-Tac-Toe", "3x3 • Sum to 15",
         "Player 1 places odd numbers (1,3,5,7,9); Player 2 places even numbers (2,4,6,8). Make any line sum to 15!",
         "3x3 • Math", "Player 1 (Odd)", "Player 2 (Even)",
         true, false, false, false, false},
        {GameId::INFINITY_XO, "Infinity Tic-Tac-Toe", "3x3 • Fading Oldest Marks",
         "Only 6 marks can exist on the board at once! Placing a 7th mark erases the oldest one. Never ends in a draw.",
         "3x3 • Endless", "Player 1 (X)", "Player 2 (O)",
         false, false, false, false, false},
        {GameId::MEMORY_XO, "Memory Tic-Tac-Toe", "3x3 • Hidden Marks Challenge",
         "Marks turn into '?' after placement! Remember where both players moved and complete 3 in a row to win.",
         "3x3 • Memory", "Player 1 (X)", "Player 2 (O)",
         false, false, false, false, true}
    };
    return games;
}

const GameMetadata& getGameMetadata(GameId id) {
    for (const auto& g : getAllGameMetadata()) {
        if (g.id == id) return g;
    }
    return getAllGameMetadata().front();
}

std::unique_ptr<GameSession> createGameSession(
    GameId id,
    const std::array<PlayerConfig, 2>& configs,
    const std::string& dictPath
) {
    switch (id) {
        case GameId::SUS: {
            auto b = std::make_shared<bgf::SUSBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'S'),
                makeCharPlayer(configs[1], 'U')
            };
            return std::make_unique<CharGameSession>(id, b, p, '.');
        }
        case GameId::FOUR_IN_A_ROW: {
            auto b = std::make_shared<bgf::FourInARowBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, '.');
        }
        case GameId::FIVE_BY_FIVE: {
            auto b = std::make_shared<bgf::FiveByFiveBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ');
        }
        case GameId::WORD_XO: {
            auto b = std::make_shared<bgf::WordBoard>(' ', dictPath);
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], '1'),
                makeCharPlayer(configs[1], '2')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ');
        }
        case GameId::MISERE_XO: {
            auto b = std::make_shared<MisereBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ');
        }
        case GameId::DIAMOND_XO: {
            auto b = std::make_shared<DiamondBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ', '#');
        }
        case GameId::FOUR_BY_FOUR: {
            auto b = std::make_shared<FourByFourBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ');
        }
        case GameId::PYRAMID_XO: {
            auto b = std::make_shared<PyramidBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ');
        }
        case GameId::NUMERICAL_XO: {
            auto b = std::make_shared<NumericalBoard>();
            std::array<std::shared_ptr<bgf::Player<int>>, 2> p = {
                makeIntPlayer(configs[0], 1),
                makeIntPlayer(configs[1], 2)
            };
            return std::make_unique<NumericGameSession>(b, p);
        }
        case GameId::INFINITY_XO: {
            auto b = std::make_shared<InfinityBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ');
        }
        case GameId::MEMORY_XO:
        default: {
            auto b = std::make_shared<bgf::MemoryBoard>();
            std::array<std::shared_ptr<bgf::Player<char>>, 2> p = {
                makeCharPlayer(configs[0], 'X'),
                makeCharPlayer(configs[1], 'O')
            };
            return std::make_unique<CharGameSession>(id, b, p, ' ');
        }
    }
}