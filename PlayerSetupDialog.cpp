#include "PlayerSetupDialog.h"
#include "Theme.h"

#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

PlayerSetupDialog::PlayerSetupDialog(const GameMetadata& meta, QWidget* parent)
    : QDialog(parent), meta_(meta) {
    setWindowTitle(QString::fromStdString(meta.title) + " - Match Setup");
    setMinimumWidth(460);
    setModal(true);

    auto* root = new QVBoxLayout(this);
    root->setSpacing(14);
    root->setContentsMargins(24, 22, 24, 22);

    auto* titleLbl = new QLabel(QString::fromStdString(meta.title), this);
    titleLbl->setStyleSheet("font-size: 22px; font-weight: 800; color: #00E5FF;");
    root->addWidget(titleLbl);

    auto* rulesLbl = new QLabel(QString::fromStdString(meta.rules), this);
    rulesLbl->setWordWrap(true);
    rulesLbl->setStyleSheet("font-size: 13px; color: #94A3B8;");
    root->addWidget(rulesLbl);

    const std::array<QString, 2> accentColors = {Theme::ACCENT_P1, Theme::ACCENT_P2};
    const std::array<std::string, 2> labels = {meta.p1Label, meta.p2Label};
    const std::array<QString, 2> defaultNames = {"Player 1", "Player 2"};

    for (int i = 0; i < 2; ++i) {
        auto* card = new QFrame(this);
        card->setStyleSheet(QString(
            "QFrame { background-color: #131A2A; border: 1px solid %1; border-radius: 12px; }"
        ).arg(accentColors[i]));

        auto* cardLayout = new QVBoxLayout(card);
        cardLayout->setSpacing(8);
        cardLayout->setContentsMargins(14, 12, 14, 12);

        auto* header = new QLabel(QString::fromStdString(labels[i]), card);
        header->setStyleSheet(QString("font-size: 14px; font-weight: 700; color: %1; border: none;")
                                  .arg(accentColors[i]));
        cardLayout->addWidget(header);

        auto* row = new QHBoxLayout();
        row->setSpacing(10);

        nameEdits_[i] = new QLineEdit(defaultNames[i], card);
        nameEdits_[i]->setPlaceholderText("Enter name...");
        row->addWidget(nameEdits_[i], 3);

        typeCombos_[i] = new QComboBox(card);
        typeCombos_[i]->addItem("Human", static_cast<int>(GuiPlayerType::HUMAN));
        typeCombos_[i]->addItem("Random Computer", static_cast<int>(GuiPlayerType::RANDOM));
        row->addWidget(typeCombos_[i], 2);

        cardLayout->addLayout(row);
        root->addWidget(card);
    }

    auto* btnRow = new QHBoxLayout();
    btnRow->addStretch();

    auto* cancelBtn = new QPushButton("Cancel", this);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnRow->addWidget(cancelBtn);

    auto* startBtn = new QPushButton("Start Match", this);
    startBtn->setObjectName("PrimaryBtn");
    startBtn->setDefault(true);
    connect(startBtn, &QPushButton::clicked, this, &QDialog::accept);
    btnRow->addWidget(startBtn);

    root->addSpacing(6);
    root->addLayout(btnRow);
}

std::array<PlayerConfig, 2> PlayerSetupDialog::playerConfigs() const {
    std::array<PlayerConfig, 2> configs;
    for (int i = 0; i < 2; ++i) {
        QString n = nameEdits_[i]->text().trimmed();
        if (n.isEmpty()) {
            n = (i == 0) ? "Player 1" : "Player 2";
        }
        configs[i].name = n.toStdString();
        configs[i].type = static_cast<GuiPlayerType>(typeCombos_[i]->currentData().toInt());
    }
    return configs;
}