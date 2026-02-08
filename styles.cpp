#include "styles.h"

const QString Styles::PRIMARY_COLOR = "#2C5F8D";
const QString Styles::SECONDARY_COLOR = "#E8F1F5";
const QString Styles::ACCENT_COLOR = "#E74C3C";
const QString Styles::BACKGROUND_COLOR = "#FFFFFF";
const QString Styles::TEXT_COLOR = "#333333";
const QString Styles::BORDER_COLOR = "#D3D3D3";

QString Styles::getMainStylesheet() {
    return QString(
        "QMainWindow {"
        "   background-color: %1;"
        "}"
        "QLabel {"
        "   color: %4;"
        "}"
        ).arg(BACKGROUND_COLOR, TEXT_COLOR, PRIMARY_COLOR, TEXT_COLOR);
}

QString Styles::getWelcomeScreenStylesheet() {
    return QString(
        "QWidget {"
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #FFFFFF, stop:1 %2);"
        "}"
        "QLabel#titleLabel {"
        "   font-size: 48px;"
        "   font-weight: bold;"
        "   color: %1;"
        "   margin: 20px;"
        "}"
        "QLabel#subtitleLabel {"
        "   font-size: 14px;"
        "   color: %4;"
        "   margin: 10px;"
        "}"
        "QPushButton {"
        "   background-color: %1;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 10px;"
        "   padding: 15px;"
        "   font-size: 16px;"
        "   font-weight: bold;"
        "   min-width: 200px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1E4259;"
        "   transform: scale(1.05);"
        "}"
        "QPushButton:pressed {"
        "   background-color: #18354A;"
        "}"
        ).arg(PRIMARY_COLOR, SECONDARY_COLOR, TEXT_COLOR);
}

QString Styles::getFormStylesheet() {
    return QString(
        "QLineEdit, QPlainTextEdit {"
        "   border: 2px solid %3;"
        "   border-radius: 5px;"
        "   padding: 8px;"
        "   font-size: 12px;"
        "   background-color: %1;"
        "}"
        "QLineEdit:focus, QPlainTextEdit:focus {"
        "   border: 2px solid %2;"
        "   background-color: #FAFAFA;"
        "}"
        "QComboBox {"
        "   border: 2px solid %3;"
        "   border-radius: 5px;"
        "   padding: 8px;"
        "   background-color: %1;"
        "}"
        "QComboBox:focus {"
        "   border: 2px solid %2;"
        "}"
        "QSpinBox, QDoubleSpinBox {"
        "   border: 2px solid %3;"
        "   border-radius: 5px;"
        "   padding: 8px;"
        "   background-color: %1;"
        "}"
        "QRadioButton {"
        "   spacing: 5px;"
        "   color: %4;"
        "}"
        "QLabel {"
        "   color: %4;"
        "   font-weight: bold;"
        "}"
        ).arg(BACKGROUND_COLOR, PRIMARY_COLOR, BORDER_COLOR, TEXT_COLOR);
}

QString Styles::getButtonStylesheet() {
    return QString(
        "QPushButton {"
        "   background-color: %1;"
        "   color: white;"
        "   border: none;"
        "   border-radius: 5px;"
        "   padding: 10px 20px;"
        "   font-weight: bold;"
        "   min-width: 80px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #1E4259;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #18354A;"
        "}"
        "QPushButton#cancelButton {"
        "   background-color: %3;"
        "}"
        "QPushButton#cancelButton:hover {"
        "   background-color: #C0392B;"
        "}"
        "QPushButton#successButton {"
        "   background-color: #27AE60;"
        "}"
        "QPushButton#successButton:hover {"
        "   background-color: #229954;"
        "}"
        ).arg(PRIMARY_COLOR, TEXT_COLOR, ACCENT_COLOR);
}

QString Styles::getTableStylesheet() {
    return QString(
        "QTableWidget {"
        "   border: 1px solid %3;"
        "   gridline-color: %3;"
        "   background-color: %1;"
        "}"
        "QTableWidget::item {"
        "   padding: 5px;"
        "   border: none;"
        "}"
        "QTableWidget::item:selected {"
        "   background-color: %2;"
        "}"
        "QHeaderView::section {"
        "   background-color: %1;"
        "   color: %4;"
        "   padding: 5px;"
        "   border-right: 1px solid %3;"
        "   border-bottom: 1px solid %3;"
        "   font-weight: bold;"
        "}"
        ).arg(BACKGROUND_COLOR, SECONDARY_COLOR, BORDER_COLOR, TEXT_COLOR);
}
