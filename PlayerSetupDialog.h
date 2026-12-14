#pragma once

#include "GameSession.h"
#include <QDialog>
#include <array>

class QLineEdit;
class QComboBox;

class PlayerSetupDialog : public QDialog {
    Q_OBJECT

public:
    explicit PlayerSetupDialog(const GameMetadata& meta, QWidget* parent = nullptr);
    std::array<PlayerConfig, 2> playerConfigs() const;

private:
    QLineEdit* nameEdits_[2]{nullptr, nullptr};
    QComboBox* typeCombos_[2]{nullptr, nullptr};
    GameMetadata meta_;
};