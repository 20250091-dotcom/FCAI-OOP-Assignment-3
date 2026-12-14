#include "MainWindow.h"
#include "PlayerSetupDialog.h"
#include "Theme.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QKeyEvent>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <cmath>

namespace {

QString playerTypeLabel(GuiPlayerType t) {
    return (t == GuiPlayerType::RANDOM) ? "RANDOM BOT" : "HUMAN";
}

} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("FCAI Board Games Arcade");
    resize(1100, 780);
    setMinimumSize(880, 660);

    auto* central = new QWidget(this);
    central->setObjectName("CentralWidget");
    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    stack_ = new QStackedWidget(central);
    mainLayout->addWidget(stack_);
    setCentralWidget(central);

    buildHomePage();
    buildArenaPage();

    stack_->setCurrentWidget(homePage_);
}

void MainWindow::buildHomePage() {
    homePage_ = new QWidget(this);
    auto* root = new QVBoxLayout(homePage_);
    root->setContentsMargins(32, 28, 32, 24);
    root->setSpacing(20);

    auto* banner = new QFrame(homePage_);
    banner->setStyleSheet(
        "QFrame { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "stop:0 #131A2A, stop:0.5 #1B2540, stop:1 #131A2A); "
        "border: 1px solid #2B3958; border-radius: 16px; }"
    );
    auto* bannerLayout = new QHBoxLayout(banner);
    bannerLayout->setContentsMargins(24, 20, 24, 20);

    auto* titleCol = new QVBoxLayout();
    titleCol->setSpacing(4);
    auto* title = new QLabel("FCAI BOARD GAMES ARCADE", banner);
    title->setStyleSheet("font-size: 26px; font-weight: 900; color: #00E5FF; letter-spacing: 1px; border: none; background: transparent;");
    auto* sub = new QLabel("11 Classic & Variant Strategy Games  •  Human vs Human & Random Bot", banner);
    sub->setStyleSheet("font-size: 13px; color: #94A3B8; border: none; background: transparent;");
    titleCol->addWidget(title);
    titleCol->addWidget(sub);
    bannerLayout->addLayout(titleCol);
    bannerLayout->addStretch();

    auto* countBadge = new QLabel("11 GAMES", banner);
    countBadge->setStyleSheet(
        "background-color: #102A3A; color: #00E5FF; border: 1px solid #00E5FF; "
        "border-radius: 14px; padding: 6px 14px; font-weight: 800; font-size: 12px;"
    );
    bannerLayout->addWidget(countBadge);
    root->addWidget(banner);

    auto* scroll = new QScrollArea(homePage_);
    scroll->setWidgetResizable(true);
    auto* gridHost = new QWidget(scroll);
    gridHost->setStyleSheet("background: transparent;");
    auto* grid = new QGridLayout(gridHost);
    grid->setSpacing(16);
    grid->setContentsMargins(4, 4, 4, 12);

    const auto& games = getAllGameMetadata();
    for (int i = 0; i < static_cast<int>(games.size()); ++i) {
        const auto& g = games[i];

        auto* card = new QFrame(gridHost);
        card->setStyleSheet(
            "QFrame { background-color: #131A2A; border: 1px solid #2B3958; border-radius: 14px; }"
            "QFrame:hover { border-color: #00E5FF; background-color: #182238; }"
        );
        auto* cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(18, 16, 18, 16);
        cardLayout->setSpacing(8);

        auto* topRow = new QHBoxLayout();
        auto* nameLbl = new QLabel(QString::fromStdString(g.title), card);
        nameLbl->setStyleSheet("font-size: 17px; font-weight: 800; color: #F1F5F9; border: none; background: transparent;");
        topRow->addWidget(nameLbl);
        topRow->addStretch();

        auto* badgeLbl = new QLabel(QString::fromStdString(g.badge), card);
        badgeLbl->setStyleSheet(
            "font-size: 11px; font-weight: 700; color: #00E5FF; background-color: #0B0F19; "
            "border: 1px solid #00E5FF; border-radius: 8px; padding: 3px 8px;"
        );
        topRow->addWidget(badgeLbl);
        cardLayout->addLayout(topRow);

        auto* subLbl = new QLabel(QString::fromStdString(g.subtitle), card);
        subLbl->setStyleSheet("font-size: 12px; font-weight: 600; color: #FFB800; border: none; background: transparent;");
        cardLayout->addWidget(subLbl);

        auto* descLbl = new QLabel(QString::fromStdString(g.rules), card);
        descLbl->setWordWrap(true);
        descLbl->setStyleSheet("font-size: 12px; color: #94A3B8; border: none; background: transparent;");
        cardLayout->addWidget(descLbl);
        cardLayout->addStretch();

        auto* playBtn = new QPushButton("Play Now", card);
        playBtn->setObjectName("PrimaryBtn");
        playBtn->setCursor(Qt::PointingHandCursor);
        GameId gid = g.id;
        connect(playBtn, &QPushButton::clicked, this, [this, gid]() {
            onGameCardClicked(gid);
        });
        cardLayout->addWidget(playBtn);

        grid->addWidget(card, i / 3, i % 3);
    }

    scroll->setWidget(gridHost);
    root->addWidget(scroll, 1);

    stack_->addWidget(homePage_);
}

void MainWindow::buildArenaPage() {
    arenaPage_ = new QWidget(this);
    auto* root = new QVBoxLayout(arenaPage_);
    root->setContentsMargins(24, 18, 24, 18);
    root->setSpacing(14);

    auto* topBar = new QHBoxLayout();
    topBar->setSpacing(12);

    auto* backBtn = new QPushButton("← Arcade", arenaPage_);
    backBtn->setCursor(Qt::PointingHandCursor);
    connect(backBtn, &QPushButton::clicked, this, &MainWindow::onBackToArcade);
    topBar->addWidget(backBtn);

    auto* titleBox = new QVBoxLayout();
    titleBox->setSpacing(2);
    arenaTitleLbl_ = new QLabel("Game Title", arenaPage_);
    arenaTitleLbl_->setStyleSheet("font-size: 20px; font-weight: 900; color: #00E5FF;");
    arenaRulesLbl_ = new QLabel("", arenaPage_);
    arenaRulesLbl_->setStyleSheet("font-size: 12px; color: #94A3B8;");
    arenaRulesLbl_->setWordWrap(true);
    titleBox->addWidget(arenaTitleLbl_);
    titleBox->addWidget(arenaRulesLbl_);
    topBar->addLayout(titleBox, 1);

    auto* setupBtn = new QPushButton("Change Players", arenaPage_);
    setupBtn->setCursor(Qt::PointingHandCursor);
    connect(setupBtn, &QPushButton::clicked, this, &MainWindow::onChangePlayers);
    topBar->addWidget(setupBtn);

    auto* restartBtn = new QPushButton("Restart", arenaPage_);
    restartBtn->setObjectName("PrimaryBtn");
    restartBtn->setCursor(Qt::PointingHandCursor);
    connect(restartBtn, &QPushButton::clicked, this, &MainWindow::onRestartMatch);
    topBar->addWidget(restartBtn);

    root->addLayout(topBar);

    auto* hudRow = new QHBoxLayout();
    hudRow->setSpacing(16);

    for (int i = 0; i < 2; ++i) {
        playerCard_[i] = new QFrame(arenaPage_);
        auto* cardLay = new QHBoxLayout(playerCard_[i]);
        cardLay->setContentsMargins(16, 10, 16, 10);

        auto* left = new QVBoxLayout();
        left->setSpacing(2);
        playerNameLbl_[i] = new QLabel("Player", playerCard_[i]);
        playerNameLbl_[i]->setStyleSheet("font-size: 15px; font-weight: 800; border: none; background: transparent;");
        playerMetaLbl_[i] = new QLabel("HUMAN", playerCard_[i]);
        playerMetaLbl_[i]->setStyleSheet("font-size: 12px; color: #94A3B8; border: none; background: transparent;");
        left->addWidget(playerNameLbl_[i]);
        left->addWidget(playerMetaLbl_[i]);
        cardLay->addLayout(left);
        cardLay->addStretch();

        playerTurnBadge_[i] = new QLabel("TURN", playerCard_[i]);
        cardLay->addWidget(playerTurnBadge_[i]);
        hudRow->addWidget(playerCard_[i], 1);
    }

    auto* midCol = new QVBoxLayout();
    midCol->setAlignment(Qt::AlignCenter);
    moveCounterLbl_ = new QLabel("Moves: 0", arenaPage_);
    moveCounterLbl_->setAlignment(Qt::AlignCenter);
    moveCounterLbl_->setStyleSheet("font-size: 13px; font-weight: 700; color: #FFB800;");
    midCol->addWidget(moveCounterLbl_);
    hudRow->insertLayout(1, midCol);

    root->addLayout(hudRow);

    statusHintLbl_ = new QLabel("", arenaPage_);
    statusHintLbl_->setAlignment(Qt::AlignCenter);
    statusHintLbl_->setStyleSheet("font-size: 13px; font-weight: 600; color: #94A3B8;");
    root->addWidget(statusHintLbl_);

    gameOverBanner_ = new QFrame(arenaPage_);
    gameOverBanner_->setStyleSheet(
        "QFrame { background-color: #162238; border: 2px solid #FFB800; border-radius: 12px; }"
    );
    auto* goLay = new QHBoxLayout(gameOverBanner_);
    goLay->setContentsMargins(20, 10, 20, 10);
    gameOverTextLbl_ = new QLabel("Winner!", gameOverBanner_);
    gameOverTextLbl_->setStyleSheet("font-size: 18px; font-weight: 900; color: #FFB800; border: none;");
    goLay->addWidget(gameOverTextLbl_);
    goLay->addStretch();

    auto* playAgainBtn = new QPushButton("Play Again", gameOverBanner_);
    playAgainBtn->setObjectName("PrimaryBtn");
    connect(playAgainBtn, &QPushButton::clicked, this, &MainWindow::onRestartMatch);
    goLay->addWidget(playAgainBtn);

    gameOverBanner_->setVisible(false);
    root->addWidget(gameOverBanner_);

    auto* boardWrap = new QHBoxLayout();
    boardWrap->addStretch();
    boardContainer_ = new QWidget(arenaPage_);
    boardGrid_ = new QGridLayout(boardContainer_);
    boardGrid_->setSpacing(8);
    boardGrid_->setContentsMargins(14, 14, 14, 14);
    boardContainer_->setStyleSheet(
        "QWidget { background-color: #131A2A; border: 1px solid #2B3958; border-radius: 16px; }"
    );
    boardWrap->addWidget(boardContainer_);
    boardWrap->addStretch();
    root->addLayout(boardWrap, 1);

    pickerContainer_ = new QWidget(arenaPage_);
    auto* pickerOuter = new QVBoxLayout(pickerContainer_);
    pickerOuter->setContentsMargins(0, 0, 0, 0);
    pickerLayout_ = new QHBoxLayout();
    pickerLayout_->setAlignment(Qt::AlignCenter);
    pickerOuter->addLayout(pickerLayout_);
    wordPickerGrid_ = nullptr;
    pickerContainer_->setVisible(false);
    root->addWidget(pickerContainer_);

    stack_->addWidget(arenaPage_);
}

QString MainWindow::resolveDictionaryPath() const {
    if (QFileInfo::exists("dic.txt")) {
        return "dic.txt";
    }
    QString appDirDic = QCoreApplication::applicationDirPath() + "/dic.txt";
    if (QFileInfo::exists(appDirDic)) {
        return appDirDic;
    }
    QString parentDic = QCoreApplication::applicationDirPath() + "/../dic.txt";
    if (QFileInfo::exists(parentDic)) {
        return parentDic;
    }
    return "dic.txt";
}

void MainWindow::onGameCardClicked(GameId id) {
    const auto& meta = getGameMetadata(id);
    PlayerSetupDialog dlg(meta, this);
    if (dlg.exec() == QDialog::Accepted) {
        startNewMatch(id, dlg.playerConfigs());
        stack_->setCurrentWidget(arenaPage_);
    }
}

void MainWindow::onBackToArcade() {
    ++matchGeneration_;
    session_.reset();
    stack_->setCurrentWidget(homePage_);
}

void MainWindow::onRestartMatch() {
    if (!session_) return;
    startNewMatch(currentGameId_, currentConfigs_);
}

void MainWindow::onChangePlayers() {
    const auto& meta = getGameMetadata(currentGameId_);
    PlayerSetupDialog dlg(meta, this);
    if (dlg.exec() == QDialog::Accepted) {
        startNewMatch(currentGameId_, dlg.playerConfigs());
    }
}

void MainWindow::startNewMatch(GameId id, const std::array<PlayerConfig, 2>& configs) {
    ++matchGeneration_;
    currentGameId_ = id;
    currentConfigs_ = configs;
    selectedOrigin_.reset();
    selectedLetter_.reset();
    selectedNumber_.reset();

    session_ = createGameSession(id, configs, resolveDictionaryPath().toStdString());

    const auto& meta = getGameMetadata(id);
    arenaTitleLbl_->setText(QString::fromStdString(meta.title));
    arenaRulesLbl_->setText(QString::fromStdString(meta.rules));

    rebuildBoardGrid();
    rebuildAuxiliaryPicker();
    refreshUI();
    scheduleAiIfNeeded();
}

void MainWindow::rebuildBoardGrid() {
    QLayoutItem* item = nullptr;
    while ((item = boardGrid_->takeAt(0)) != nullptr) {
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
    cellButtons_.clear();

    if (!session_) return;

    int R = session_->rows();
    int C = session_->cols();
    cellButtons_.assign(R, std::vector<QPushButton*>(C, nullptr));

    int cellSize = 86;
    if (R >= 6 || C >= 6) cellSize = 58;
    else if (R == 5 || C == 5) cellSize = 66;
    else if (R == 4 || C == 4) cellSize = 76;

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            auto* btn = new QPushButton("", boardContainer_);
            btn->setFixedSize(cellSize, cellSize);
            btn->setCursor(Qt::PointingHandCursor);

            if (!session_->isPlayableCell(r, c)) {
                btn->setEnabled(false);
                btn->setStyleSheet("QPushButton { background: transparent; border: none; padding: 0px; }");
            } else {
                connect(btn, &QPushButton::clicked, this, [this, r, c]() {
                    onCellClicked(r, c);
                });
            }

            boardGrid_->addWidget(btn, r, c);
            cellButtons_[r][c] = btn;
        }
    }
}

void MainWindow::rebuildAuxiliaryPicker() {
    QLayoutItem* item = nullptr;
    while ((item = pickerLayout_->takeAt(0)) != nullptr) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }
    wordPickerGrid_ = nullptr;

    if (!session_) {
        pickerContainer_->setVisible(false);
        return;
    }

    const auto& meta = getGameMetadata(currentGameId_);
    bool humanTurn = (session_->status() == GuiGameStatus::IN_PROGRESS &&
                      session_->currentPlayerType() == GuiPlayerType::HUMAN);

    if (meta.isNumeric && humanTurn) {
        pickerContainer_->setVisible(true);
        auto* lbl = new QLabel("Select Number:", pickerContainer_);
        lbl->setStyleSheet("font-size: 13px; font-weight: 700; color: #94A3B8; margin-right: 8px;");
        pickerLayout_->addWidget(lbl);

        auto nums = session_->availableNumbersForCurrentPlayer();
        if (selectedNumber_.has_value()) {
            bool stillAvail = false;
            for (int n : nums) {
                if (n == *selectedNumber_) stillAvail = true;
            }
            if (!stillAvail) selectedNumber_.reset();
        }
        if (!selectedNumber_.has_value() && !nums.empty()) {
            selectedNumber_ = nums.front();
        }

        for (int n : nums) {
            auto* btn = new QPushButton(QString::number(n), pickerContainer_);
            btn->setFixedSize(48, 42);
            btn->setCursor(Qt::PointingHandCursor);
            bool active = (selectedNumber_.has_value() && *selectedNumber_ == n);
            QString accent = (session_->currentTurnIndex() == 0) ? Theme::ACCENT_P1 : Theme::ACCENT_P2;
            btn->setStyleSheet(active
                ? QString("background-color: %1; color: #0B0F19; border: none; border-radius: 8px; padding: 0px; font-weight: 900; font-size: 16px;").arg(accent)
                : "background-color: #1A2338; color: #F1F5F9; border: 1px solid #2B3958; border-radius: 8px; padding: 0px; font-weight: 700; font-size: 15px;"
            );
            connect(btn, &QPushButton::clicked, this, [this, n]() {
                selectedNumber_ = n;
                rebuildAuxiliaryPicker();
            });
            pickerLayout_->addWidget(btn);
        }
    } else if (meta.isWordGame && humanTurn) {
        pickerContainer_->setVisible(true);
        auto* gridHost = new QWidget(pickerContainer_);
        wordPickerGrid_ = new QGridLayout(gridHost);
        wordPickerGrid_->setSpacing(6);
        wordPickerGrid_->setContentsMargins(0, 0, 0, 0);

        for (int i = 0; i < 26; ++i) {
            char ch = static_cast<char>('A' + i);
            auto* btn = new QPushButton(QString(QChar(ch)), gridHost);
            btn->setFixedSize(42, 40);
            btn->setCursor(Qt::PointingHandCursor);
            bool active = (selectedLetter_.has_value() && *selectedLetter_ == ch);
            QString accent = (session_->currentTurnIndex() == 0) ? Theme::ACCENT_P1 : Theme::ACCENT_P2;
            btn->setStyleSheet(active
                ? QString("background-color: %1; color: #0B0F19; border: none; border-radius: 8px; padding: 0px; font-weight: 900; font-size: 15px;").arg(accent)
                : "background-color: #1A2338; color: #F1F5F9; border: 1px solid #2B3958; border-radius: 8px; padding: 0px; font-weight: 700; font-size: 14px;"
            );
            connect(btn, &QPushButton::clicked, this, [this, ch]() {
                selectedLetter_ = ch;
                rebuildAuxiliaryPicker();
                refreshUI();
            });
            wordPickerGrid_->addWidget(btn, i / 13, i % 13);
        }
        pickerLayout_->addWidget(gridHost);
    } else {
        pickerContainer_->setVisible(false);
    }
}

void MainWindow::refreshUI() {
    if (!session_) return;

    const auto& meta = getGameMetadata(currentGameId_);
    bool gameOver = (session_->status() != GuiGameStatus::IN_PROGRESS);
    bool revealBoard = (gameOver && meta.isMemoryGame);
    auto matrix = session_->displayMatrix(revealBoard);

    int R = session_->rows();
    int C = session_->cols();
    int fontPx = (R >= 6 || C >= 6) ? 20 : (R >= 5 ? 22 : 28);

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            QPushButton* btn = cellButtons_[r][c];
            if (!btn || !session_->isPlayableCell(r, c)) continue;

            QString txt = QString::fromStdString(matrix[r][c]);
            btn->setText(txt);

            std::string owner = session_->cellOwnerTag(r, c);
            bool isSelectedOrigin = (selectedOrigin_.has_value() &&
                                     selectedOrigin_->first == r &&
                                     selectedOrigin_->second == c);
            bool isValidTarget = false;
            if (meta.isPieceMoving && selectedOrigin_.has_value() && session_->isCellEmpty(r, c)) {
                int dist = std::abs(selectedOrigin_->first - r) + std::abs(selectedOrigin_->second - c);
                if (dist == 1) isValidTarget = true;
            }

            QString bg = "#1A2338";
            QString fg = "#F1F5F9";
            QString border = "#2B3958";

            if (owner == "P1") {
                bg = "#0D2436";
                fg = Theme::ACCENT_P1;
                border = "#008BA3";
            } else if (owner == "P2") {
                bg = "#2B1222";
                fg = Theme::ACCENT_P2;
                border = "#B02459";
            } else if (owner == "MEM") {
                bg = "#1F1638";
                fg = Theme::ACCENT_PURPLE;
                border = Theme::ACCENT_PURPLE;
            } else if (owner == "WORD") {
                bg = "#142736";
                fg = "#00E5FF";
                border = "#2B4C6F";
            }

            if (isSelectedOrigin) {
                border = Theme::ACCENT_GOLD;
                bg = "#2E2510";
            } else if (isValidTarget) {
                border = Theme::ACCENT_GREEN;
                bg = "#0F2922";
            }

            btn->setStyleSheet(QString(
                "QPushButton { background-color: %1; color: %2; border: 2px solid %3; "
                "border-radius: 10px; padding: 0px; font-size: %4px; font-weight: 900; }"
                "QPushButton:hover { border-color: #F1F5F9; }"
            ).arg(bg, fg, border).arg(fontPx));
        }
    }

    int activeIdx = session_->currentTurnIndex();
    auto susScores = session_->susScores();

    for (int i = 0; i < 2; ++i) {
        QString accent = (i == 0) ? Theme::ACCENT_P1 : Theme::ACCENT_P2;
        bool active = (!gameOver && activeIdx == i);

        playerCard_[i]->setStyleSheet(QString(
            "QFrame { background-color: %1; border: 2px solid %2; border-radius: 12px; }"
        ).arg(active ? "#18233C" : "#131A2A", active ? accent : "#2B3958"));

        playerNameLbl_[i]->setText(QString::fromStdString(session_->playerName(i)));
        playerNameLbl_[i]->setStyleSheet(QString("font-size: 15px; font-weight: 800; color: %1; border: none; background: transparent;").arg(accent));

        QString metaStr = playerTypeLabel(session_->playerType(i)) + "  •  " +
                          QString::fromStdString(session_->playerSymbolText(i));
        if (currentGameId_ == GameId::SUS) {
            int sc = (i == 0) ? susScores.first : susScores.second;
            metaStr += QString("  •  Score: %1").arg(sc);
        }
        playerMetaLbl_[i]->setText(metaStr);

        if (active) {
            QString badgeTxt = (session_->currentPlayerType() == GuiPlayerType::HUMAN) ? "YOUR TURN" : "THINKING...";
            playerTurnBadge_[i]->setText(badgeTxt);
            playerTurnBadge_[i]->setStyleSheet(QString(
                "background-color: %1; color: #0B0F19; border-radius: 8px; padding: 4px 10px; font-weight: 900; font-size: 11px;"
            ).arg(accent));
            playerTurnBadge_[i]->setVisible(true);
        } else {
            playerTurnBadge_[i]->setVisible(false);
        }
    }

    moveCounterLbl_->setText(QString("Moves: %1").arg(session_->moveCount()));

    if (gameOver) {
        gameOverTextLbl_->setText(QString::fromStdString(session_->statusMessage()));
        gameOverBanner_->setVisible(true);
        statusHintLbl_->setText("Match complete.");
    } else {
        gameOverBanner_->setVisible(false);
        if (session_->currentPlayerType() != GuiPlayerType::HUMAN) {
            statusHintLbl_->setText(QString::fromStdString(session_->currentPlayerName()) + " is thinking...");
        } else if (meta.isPieceMoving) {
            statusHintLbl_->setText(selectedOrigin_.has_value()
                ? "Click a highlighted green adjacent cell to move your token."
                : "Click one of your tokens to select it.");
        } else if (meta.isWordGame) {
            statusHintLbl_->setText(selectedLetter_.has_value()
                ? QString("Selected letter '%1' — click an empty cell to place it.").arg(QChar(*selectedLetter_))
                : "Pick a letter (A-Z) below or type on your keyboard, then click a cell.");
        } else if (meta.isNumeric) {
            statusHintLbl_->setText(selectedNumber_.has_value()
                ? QString("Selected number %1 — click an empty cell to place it.").arg(*selectedNumber_)
                : "Pick a number below, then click an empty cell.");
        } else if (meta.isColumnDrop) {
            statusHintLbl_->setText("Click any cell in a column (0-6) to drop your piece.");
        } else {
            statusHintLbl_->setText("Click an empty cell to place your mark.");
        }
    }
}

void MainWindow::onCellClicked(int r, int c) {
    if (!session_) return;
    if (session_->status() != GuiGameStatus::IN_PROGRESS) return;
    if (session_->currentPlayerType() != GuiPlayerType::HUMAN) return;

    const auto& meta = getGameMetadata(currentGameId_);
    bool moved = false;

    if (meta.isPieceMoving) {
        std::string owner = session_->cellOwnerTag(r, c);
        std::string myTag = (session_->currentTurnIndex() == 0) ? "P1" : "P2";

        if (owner == myTag) {
            if (selectedOrigin_.has_value() &&
                selectedOrigin_->first == r && selectedOrigin_->second == c) {
                selectedOrigin_.reset();
            } else {
                selectedOrigin_ = std::make_pair(r, c);
            }
            refreshUI();
            return;
        }
        if (selectedOrigin_.has_value() && session_->isCellEmpty(r, c)) {
            moved = session_->submitPieceMove(selectedOrigin_->first, selectedOrigin_->second, r, c);
            if (moved) {
                selectedOrigin_.reset();
            }
        }
    } else if (meta.isWordGame) {
        if (!selectedLetter_.has_value()) {
            statusHintLbl_->setText("Please select a letter (A-Z) below first!");
            return;
        }
        moved = session_->submitWordMove(r, c, *selectedLetter_);
        if (moved) {
            selectedLetter_.reset();
        }
    } else if (meta.isNumeric) {
        if (!selectedNumber_.has_value()) {
            statusHintLbl_->setText("Please select a number below first!");
            return;
        }
        moved = session_->submitNumericMove(r, c, *selectedNumber_);
        if (moved) {
            selectedNumber_.reset();
        }
    } else {
        moved = session_->submitStandardMove(r, c);
    }

    if (moved) {
        rebuildAuxiliaryPicker();
        refreshUI();
        scheduleAiIfNeeded();
    } else {
        statusHintLbl_->setText("Invalid move! Try another cell.");
    }
}

void MainWindow::scheduleAiIfNeeded() {
    if (!session_) return;
    if (session_->status() != GuiGameStatus::IN_PROGRESS) return;
    if (session_->currentPlayerType() == GuiPlayerType::HUMAN) return;

    int gen = matchGeneration_;
    QTimer::singleShot(350, this, [this, gen]() {
        if (gen == matchGeneration_) {
            processAiTurn();
        }
    });
}

void MainWindow::processAiTurn() {
    if (!session_) return;
    if (session_->status() != GuiGameStatus::IN_PROGRESS) return;
    if (session_->currentPlayerType() == GuiPlayerType::HUMAN) return;

    session_->stepAI();
    rebuildAuxiliaryPicker();
    refreshUI();
    scheduleAiIfNeeded();
}

void MainWindow::keyPressEvent(QKeyEvent* event) {
    if (session_ && session_->status() == GuiGameStatus::IN_PROGRESS &&
        session_->currentPlayerType() == GuiPlayerType::HUMAN) {
        const auto& meta = getGameMetadata(currentGameId_);
        QString txt = event->text().toUpper();
        if (meta.isWordGame && txt.size() == 1 && txt[0].isLetter()) {
            char ch = txt[0].toLatin1();
            if (ch >= 'A' && ch <= 'Z') {
                selectedLetter_ = ch;
                rebuildAuxiliaryPicker();
                refreshUI();
                return;
            }
        }
        if (meta.isNumeric && txt.size() == 1 && txt[0].isDigit()) {
            int val = txt[0].digitValue();
            auto avail = session_->availableNumbersForCurrentPlayer();
            for (int n : avail) {
                if (n == val) {
                    selectedNumber_ = val;
                    rebuildAuxiliaryPicker();
                    refreshUI();
                    return;
                }
            }
        }
    }
    QMainWindow::keyPressEvent(event);
}