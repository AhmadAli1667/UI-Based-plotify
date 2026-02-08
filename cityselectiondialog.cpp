#include "cityselectiondialog.h"
#include "plotdatamanager.h"
#include "styles.h"
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFont>
#include <QPushButton>
#include <QScrollArea>

CitySelectionDialog::CitySelectionDialog(QWidget *parent)
    : QDialog(parent), selectedCityIndex(-1) {
    setupUI();
}

void CitySelectionDialog::setupUI() {
    setWindowTitle("Select City");
    setGeometry(100, 100, 800, 600);
    setStyleSheet(Styles::getFormStylesheet());
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Header
    QLabel *headerLabel = new QLabel("𝐖𝐞 𝐡𝐚𝐯𝐞 𝐩𝐫𝐨𝐩𝐞𝐫𝐭𝐢𝐞𝐬 𝐢𝐧 𝐭𝐡𝐞𝐬𝐞 𝐜𝐢𝐭𝐢𝐞𝐬:");
    QFont headerFont("Arial", 14, QFont::Bold);
    headerLabel->setFont(headerFont);
    headerLabel->setStyleSheet("color: #2C5F8D;");
    mainLayout->addWidget(headerLabel);
    
    // Scroll area for city buttons
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setStyleSheet("QScrollArea { border: 1px solid #D3D3D3; border-radius: 5px; }");
    
    QWidget *scrollWidget = new QWidget();
    QGridLayout *gridLayout = new QGridLayout(scrollWidget);
    gridLayout->setSpacing(10);
    gridLayout->setContentsMargins(10, 10, 10, 10);
    
    QStringList cityNames = PlotDataManager::getAllCityNames();
    
    for (int i = 0; i < PlotDataManager::NUM_CITIES; i++) {
        QPushButton *cityButton = new QPushButton(cityNames[i]);
        cityButton->setMinimumHeight(50);
        cityButton->setFont(QFont("Arial", 12, QFont::Bold));
        cityButton->setCursor(Qt::PointingHandCursor);
        cityButton->setStyleSheet(
            "QPushButton {"
            "   background-color: white;"
            "   color: #2C5F8D;"
            "   border: 2px solid #2C5F8D;"
            "   border-radius: 5px;"
            "   padding: 10px;"
            "   font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "   background-color: #E8F1F5;"
            "   border: 2px solid #1E4259;"
            "}"
            "QPushButton:pressed {"
            "   background-color: #2C5F8D;"
            "   color: white;"
            "}"
        );
        
        int row = i / 2;
        int col = i % 2;
        gridLayout->addWidget(cityButton, row, col);
        
        connect(cityButton, &QPushButton::clicked, this, [this, i]() {
            onCityButtonClicked(i);
        });
    }
    
    scrollArea->setWidget(scrollWidget);
    mainLayout->addWidget(scrollArea);
}

void CitySelectionDialog::onCityButtonClicked(int index) {
    selectedCityIndex = index;
    accept();
}

int CitySelectionDialog::getSelectedCityIndex() const {
    return selectedCityIndex;
}
