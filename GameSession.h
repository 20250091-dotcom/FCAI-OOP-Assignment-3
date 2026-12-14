#pragma once

#include <array>
#include <memory>
#include <string>
#include <utility>
#include <vector>

enum class GameId {
    SUS = 0,
    FOUR_IN_A_ROW,
    FIVE_BY_FIVE,
    WORD_XO,
    MISERE_XO,
    DIAMOND_XO,
    FOUR_BY_FOUR,
    PYRAMID_XO,
    NUMERICAL_XO,
    INFINITY_XO,
    MEMORY_XO
};

enum class GuiPlayerType {
    HUMAN = 0,
    RANDOM = 1
};

enum class GuiGameStatus {
    IN_PROGRESS,
    WIN,
    LOSE,
    DRAW
};

struct GameMetadata {
    GameId id;
    std::string title;
    std::string subtitle;
    std::string rules;
    std::string badge;
    std::string p1Label;
    std::string p2Label;
    bool isNumeric;
    bool isWordGame;
    bool isPieceMoving;
    bool isColumnDrop;
    bool isMemoryGame;
};

struct PlayerConfig {
    std::string name;
    GuiPlayerType type;
};

class GameSession {
public:
    virtual ~GameSession() = default;

    virtual GameId gameId() const = 0;
    virtual int rows() const = 0;
    virtual int cols() const = 0;
    virtual std::vector<std::vector<std::string>> displayMatrix(bool revealAll = false) const = 0;
    virtual bool isPlayableCell(int r, int c) const = 0;
    virtual bool isCellEmpty(int r, int c) const = 0;
    virtual std::string cellOwnerTag(int r, int c) const = 0;

    virtual int currentTurnIndex() const = 0;
    virtual std::string currentPlayerName() const = 0;
    virtual std::string currentPlayerSymbolText() const = 0;
    virtual GuiPlayerType currentPlayerType() const = 0;

    virtual std::string playerName(int idx) const = 0;
    virtual GuiPlayerType playerType(int idx) const = 0;
    virtual std::string playerSymbolText(int idx) const = 0;

    virtual int moveCount() const = 0;
    virtual GuiGameStatus status() const = 0;
    virtual std::string statusMessage() const = 0;

    virtual bool submitStandardMove(int r, int c) = 0;
    virtual bool submitWordMove(int r, int c, char letter) = 0;
    virtual bool submitNumericMove(int r, int c, int number) = 0;
    virtual bool submitPieceMove(int fromR, int fromC, int toR, int toC) = 0;
    virtual bool stepAI() = 0;

    virtual std::vector<int> availableNumbersForCurrentPlayer() const { return {}; }
    virtual std::pair<int, int> susScores() const { return {0, 0}; }
};

const std::vector<GameMetadata>& getAllGameMetadata();
const GameMetadata& getGameMetadata(GameId id);

std::unique_ptr<GameSession> createGameSession(
    GameId id,
    const std::array<PlayerConfig, 2>& configs,
    const std::string& dictPath = "dic.txt"
);