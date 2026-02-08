#include "welcomescreen.h"
#include "styles.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFont>

WelcomeScreen::WelcomeScreen(QWidget *parent)
    : QWidget(parent) {
    setupUI();
}

void WelcomeScreen::setupUI() {
    setWindowTitle("Plotify - Welcome");
    setStyleSheet(Styles::getWelcomeScreenStylesheet());
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(30);
    mainLayout->setContentsMargins(50, 50, 50, 50);
    
    // Title
    QLabel *titleLabel = new QLabel("🏘️ PLOTIFY 🏘️");
    titleLabel->setObjectName("titleLabel");
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont("Arial", 48, QFont::Bold);
    titleLabel->setFont(titleFont);
    
    // Subtitle
    QLabel *subtitleLabel = new QLabel(
        "Your Next Home Awaits\n"
        "Simplified Real Estate Transactions");
    subtitleLabel->setObjectName("subtitleLabel");
    subtitleLabel->setAlignment(Qt::AlignCenter);
    QFont subtitleFont("Arial", 14);
    subtitleLabel->setFont(subtitleFont);
    
    // Description
    QLabel *descriptionLabel = new QLabel(
        "Plotify is a modern real estate platform that makes it easy to buy and sell plots. "
        "Browse our extensive collection of properties across 20 cities and find your perfect match.");
    descriptionLabel->setAlignment(Qt::AlignCenter);
    descriptionLabel->setWordWrap(true);
    QFont descFont("Arial", 12);
    descriptionLabel->setFont(descFont);
    descriptionLabel->setStyleSheet("color: #666666; margin: 10px;");
    
    // Buttons layout
    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->setSpacing(30);
    buttonsLayout->setContentsMargins(50, 20, 50, 20);
    
    buyButton = new QPushButton("🛒 Buy a Plot");
    buyButton->setMinimumSize(250, 80);
    buyButton->setMaximumSize(250, 80);
    buyButton->setFont(QFont("Arial", 16, QFont::Bold));
    buyButton->setCursor(Qt::PointingHandCursor);
    buyButton->setStyleSheet(Styles::getButtonStylesheet());
    
    sellButton = new QPushButton("🏷️ Sell a Plot");
    sellButton->setMinimumSize(250, 80);
    sellButton->setMaximumSize(250, 80);
    sellButton->setFont(QFont("Arial", 16, QFont::Bold));
    sellButton->setCursor(Qt::PointingHandCursor);
    sellButton->setStyleSheet(Styles::getButtonStylesheet());
    
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(buyButton);
    buttonsLayout->addWidget(sellButton);
    buttonsLayout->addStretch();
    
    mainLayout->addStretch();
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addWidget(descriptionLabel);
    mainLayout->addSpacing(20);
    mainLayout->addLayout(buttonsLayout);
    mainLayout->addStretch();
    
    connect(buyButton, &QPushButton::clicked, this, &WelcomeScreen::buyClicked);
    connect(sellButton, &QPushButton::clicked, this, &WelcomeScreen::sellClicked);
}
