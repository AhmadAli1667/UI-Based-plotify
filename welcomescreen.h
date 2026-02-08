#ifndef WELCOMESCREEN_H
#define WELCOMESCREEN_H

#include <QWidget>
#include <QPushButton>

class WelcomeScreen : public QWidget {
    Q_OBJECT
    
public:
    WelcomeScreen(QWidget *parent = nullptr);
    
signals:
    void buyClicked();
    void sellClicked();
    
private:
    void setupUI();
    
    QPushButton *buyButton;
    QPushButton *sellButton;
};

#endif // WELCOMESCREEN_H
