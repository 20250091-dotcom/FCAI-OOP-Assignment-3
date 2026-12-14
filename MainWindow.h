#pragma once

#include "GameSession.h"
#include <QMainWindow>
#include <array>
#include <memory>
#include <optional>
#include <vector>

class QFrame;
class QGridLayout;
class QHBoxLayout;
class QKeyEvent;
class QLabel;
class QPushButton;
class QStackedWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void keyPressEvent(QKeyEvent* event) override;

private slots:
    void onGameCardClicked(GameId id);
    void onBackToArcade();
    void onRestartMatch();
    void onChangePlayers();
    void onCellClicked(int r, int c);
    void processAiTurn();

private:
    void buildHomePage();
    void buildArenaPage();
    void startNewMatch(GameId id, const std::array<PlayerConfig, 2>& configs);
    void rebuildBoardGrid();
    void rebuildAuxiliaryPicker();
    void refreshUI();
    void scheduleAiIfNeeded();
    QString resolveDictionaryPath() const;

    QStackedWidget* stack_{nullptr};
    QWidget* homePage_{nullptr};
    QWidget* arenaPage_{nullptr};

    QLabel* arenaTitleLbl_{nullptr};
    QLabel* arenaRulesLbl_{nullptr};
    QFrame* playerCard_[2]{nullptr, nullptr};
    QLabel* playerNameLbl_[2]{nullptr, nullptr};
    QLabel* playerMetaLbl_[2]{nullptr, nullptr};
    QLabel* playerTurnBadge_[2]{nullptr, nullptr};
    QLabel* moveCounterLbl_{nullptr};
    QLabel* statusHintLbl_{nullptr};

    QWidget* boardContainer_{nullptr};
    QGridLayout* boardGrid_{nullptr};
    std::vector<std::vector<QPushButton*>> cellButtons_;

    QWidget* pickerContainer_{nullptr};
    QHBoxLayout* pickerLayout_{nullptr};
    QGridLayout* wordPickerGrid_{nullptr};

    QFrame* gameOverBanner_{nullptr};
    QLabel* gameOverTextLbl_{nullptr};

    std::unique_ptr<GameSession> session_;
    GameId currentGameId_{GameId::SUS};
    std::array<PlayerConfig, 2> currentConfigs_;
    int matchGeneration_{0};

    std::optional<std::pair<int, int>> selectedOrigin_;
    std::optional<char> selectedLetter_;
    std::optional<int> selectedNumber_;
};