#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "plotdatamanager.h"
#include "welcomescreen.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
    
public:
    MainWindow(QWidget *parent = nullptr);
    
private:
    void setupUI();
    void loadData();
    
    QStackedWidget *stackedWidget;
    WelcomeScreen *welcomeScreen;
    PlotDataManager *dataManager;
    
private slots:
    void onBuySwitched();
    void onSellSwitched();
    void onFlowCompleted();
};

#endif // MAINWINDOW_H
