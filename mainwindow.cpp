#include "mainwindow.h"
#include "cityselectiondialog.h"
#include "buyflowdialog.h"
#include "sellflowdialog.h"
#include "styles.h"
#include <QApplication>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle("Plotify - Real Estate Management");
    setGeometry(100, 100, 1000, 700);
    setWindowIcon(QIcon());
    
    dataManager = new PlotDataManager();
    loadData();
    
    setupUI();
    
    setStyleSheet(Styles::getMainStylesheet());
}

void MainWindow::setupUI() {
    stackedWidget = new QStackedWidget();
    setCentralWidget(stackedWidget);
    
    welcomeScreen = new WelcomeScreen();
    stackedWidget->addWidget(welcomeScreen);
    
    connect(welcomeScreen, &WelcomeScreen::buyClicked, this, &MainWindow::onBuySwitched);
    connect(welcomeScreen, &WelcomeScreen::sellClicked, this, &MainWindow::onSellSwitched);
}

void MainWindow::loadData() {
    dataManager->loadAllPlots();
}

void MainWindow::onBuySwitched() {
    // Show city selection dialog
    CitySelectionDialog cityDialog(this);
    if (cityDialog.exec() == QDialog::Accepted) {
        int cityIndex = cityDialog.getSelectedCityIndex();
        if (cityIndex >= 0) {
            // Show buy flow dialog
            BuyFlowDialog buyDialog(cityIndex, dataManager, this);
            buyDialog.exec();
        }
    }
}

void MainWindow::onSellSwitched() {
    // Show city selection dialog
    CitySelectionDialog cityDialog(this);
    if (cityDialog.exec() == QDialog::Accepted) {
        int cityIndex = cityDialog.getSelectedCityIndex();
        if (cityIndex >= 0) {
            // Show sell flow dialog
            SellFlowDialog sellDialog(cityIndex, dataManager, this);
            if (sellDialog.exec() == QDialog::Accepted) {
                // Data is auto-saved by dataManager
            }
        }
    }
}

void MainWindow::onFlowCompleted() {
    stackedWidget->setCurrentWidget(welcomeScreen);
}
