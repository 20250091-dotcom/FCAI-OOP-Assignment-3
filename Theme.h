#pragma once

#include <QString>

namespace Theme {

inline const QString BG_DARK       = "#0B0F19";
inline const QString BG_SURFACE    = "#131A2A";
inline const QString BG_CARD       = "#1A2338";
inline const QString BG_CARD_HOVER = "#232F4B";
inline const QString BORDER_SUBTLE = "#2B3958";

inline const QString TEXT_PRIMARY  = "#F1F5F9";
inline const QString TEXT_MUTED    = "#94A3B8";

inline const QString ACCENT_P1     = "#00E5FF"; // Neon Cyan
inline const QString ACCENT_P2     = "#FF3B7F"; // Neon Magenta
inline const QString ACCENT_GOLD   = "#FFB800"; // Arcade Gold
inline const QString ACCENT_GREEN  = "#10B981"; // Valid Move Green
inline const QString ACCENT_PURPLE = "#8B5CF6"; // Memory Purple

inline QString globalStylesheet() {
    return R"(
        QMainWindow, QDialog {
            background-color: #0B0F19;
            color: #F1F5F9;
            font-family: "Segoe UI", "Inter", "Roboto", sans-serif;
        }
        QWidget#CentralWidget {
            background-color: #0B0F19;
        }
        QLabel {
            color: #F1F5F9;
        }
        QPushButton {
            background-color: #1A2338;
            color: #F1F5F9;
            border: 1px solid #2B3958;
            border-radius: 10px;
            padding: 8px 16px;
            font-weight: 600;
            font-size: 13px;
        }
        QPushButton:hover {
            background-color: #232F4B;
            border-color: #00E5FF;
        }
        QPushButton:pressed {
            background-color: #141C2E;
        }
        QPushButton:disabled {
            background-color: #101522;
            color: #475569;
            border-color: #1E293B;
        }
        QPushButton#PrimaryBtn {
            background-color: #00B8D4;
            color: #06101C;
            border: none;
            font-weight: 700;
        }
        QPushButton#PrimaryBtn:hover {
            background-color: #00E5FF;
        }
        QLineEdit, QComboBox {
            background-color: #131A2A;
            color: #F1F5F9;
            border: 1px solid #2B3958;
            border-radius: 8px;
            padding: 8px 12px;
            font-size: 13px;
        }
        QLineEdit:focus, QComboBox:focus {
            border: 1px solid #00E5FF;
        }
        QComboBox QAbstractItemView {
            background-color: #131A2A;
            color: #F1F5F9;
            selection-background-color: #232F4B;
            selection-color: #00E5FF;
            border: 1px solid #2B3958;
        }
        QScrollArea {
            border: none;
            background-color: transparent;
        }
        QScrollBar:vertical {
            background: #0B0F19;
            width: 8px;
            margin: 0px;
        }
        QScrollBar::handle:vertical {
            background: #2B3958;
            border-radius: 4px;
            min-height: 24px;
        }
        QScrollBar::handle:vertical:hover {
            background: #00E5FF;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0px;
        }
    )";
}

}