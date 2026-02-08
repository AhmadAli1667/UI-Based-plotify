#include "buyflowdialog.h"
#include "plotlistingview.h"
#include "styles.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QPushButton>
#include <QMessageBox>
#include <QButtonGroup>
#include <QFont>
#include <QIntValidator>

BuyFlowDialog::BuyFlowDialog(int cityIndex, PlotDataManager *manager, QWidget *parent)
    : QDialog(parent), cityIndex(cityIndex), dataManager(manager) {
    setupUI();
}

void BuyFlowDialog::setupUI() {
    setWindowTitle("Buy a Plot - " + PlotDataManager::getCityName(cityIndex));
    setGeometry(100, 100, 600, 500);
    setStyleSheet(Styles::getFormStylesheet());
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Header
    QLabel *headerLabel = new QLabel("Search for Your Perfect Plot");
    QFont headerFont("Arial", 14, QFont::Bold);
    headerLabel->setFont(headerFont);
    headerLabel->setStyleSheet("color: #2C5F8D;");
    mainLayout->addWidget(headerLabel);
    
    // Criteria form
    setupBuyCriteriaForm();
    QGroupBox *criteriaGroup = new QGroupBox("Filter by Criteria");
    QVBoxLayout *criteriaLayout = new QVBoxLayout(criteriaGroup);
    
    QLabel *priceLabel = new QLabel("Maximum Price (PKR):");
    maxPriceEdit = new QLineEdit();
    maxPriceEdit->setPlaceholderText("e.g., 5000000");
    maxPriceEdit->setValidator(new QIntValidator(0, 1000000000, this));
    criteriaLayout->addWidget(priceLabel);
    criteriaLayout->addWidget(maxPriceEdit);
    
    QLabel *typeLabel = new QLabel("Plot Type:");
    residentialRadio = new QRadioButton("Residential");
    commercialRadio = new QRadioButton("Commercial");
    residentialRadio->setChecked(true);
    QHBoxLayout *typeLayout = new QHBoxLayout();
    typeLayout->addWidget(residentialRadio);
    typeLayout->addWidget(commercialRadio);
    typeLayout->addStretch();
    criteriaLayout->addLayout(typeLayout);
    
    QLabel *sizeLabel = new QLabel("Minimum Size:");
    QHBoxLayout *sizeLayout = new QHBoxLayout();
    sizeSpinBox = new QDoubleSpinBox();
    sizeSpinBox->setMinimum(0.5);
    sizeSpinBox->setMaximum(1000);
    sizeSpinBox->setValue(1.0);
    sizeSpinBox->setDecimals(2);
    unitComboBox = new QComboBox();
    unitComboBox->addItems({"Marla", "Kanal"});
    sizeLayout->addWidget(sizeSpinBox);
    sizeLayout->addWidget(unitComboBox);
    sizeLayout->addStretch();
    criteriaLayout->addWidget(sizeLabel);
    criteriaLayout->addLayout(sizeLayout);
    
    mainLayout->addWidget(criteriaGroup);
    
    // Options
    QLabel *optionsLabel = new QLabel("Choose an Option:");
    optionsLabel->setFont(QFont("Arial", 11, QFont::Bold));
    optionsLabel->setStyleSheet("color: #2C5F8D; margin-top: 10px;");
    mainLayout->addWidget(optionsLabel);
    
    // Buttons
    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch();
    
    QPushButton *searchButton = new QPushButton("🔍 Search by Criteria");
    searchButton->setFont(QFont("Arial", 12, QFont::Bold));
    searchButton->setMinimumWidth(150);
    searchButton->setStyleSheet(Styles::getButtonStylesheet());
    
    QPushButton *browseButton = new QPushButton("📊 Browse All Plots");
    browseButton->setFont(QFont("Arial", 12, QFont::Bold));
    browseButton->setMinimumWidth(150);
    browseButton->setStyleSheet(Styles::getButtonStylesheet());
    
    QPushButton *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    cancelButton->setFont(QFont("Arial", 11));
    cancelButton->setMinimumWidth(100);
    cancelButton->setStyleSheet(Styles::getButtonStylesheet());
    
    buttonsLayout->addWidget(searchButton);
    buttonsLayout->addWidget(browseButton);
    buttonsLayout->addWidget(cancelButton);
    
    mainLayout->addLayout(buttonsLayout);
    mainLayout->addStretch();
    
    connect(searchButton, &QPushButton::clicked, this, &BuyFlowDialog::onCriteriaSearch);
    connect(browseButton, &QPushButton::clicked, this, &BuyFlowDialog::onSelectByIndex);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void BuyFlowDialog::setupBuyCriteriaForm() {
    // Form setup happens in setupUI
}

void BuyFlowDialog::setupIndexSelectionForm() {
    // Index selection is handled in onSelectByIndex
}

void BuyFlowDialog::onCriteriaSearch() {
    if (maxPriceEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a maximum price.");
        return;
    }
    
    long long maxPrice = maxPriceEdit->text().toLongLong();
    int typeRequired = residentialRadio->isChecked() ? 1 : 2;
    
    double size = sizeSpinBox->value();
    char unit = (unitComboBox->currentIndex() == 0) ? 'm' : 'k';
    double sizeRequired = PlotDataManager::convertToMarla(size, unit);
    
    // Find matching plots
    int matchCount = dataManager->findMatchingPlots(cityIndex, maxPrice, typeRequired, sizeRequired);
    
    if (matchCount == 0) {
        QMessageBox::information(this, "No Matches",
            "No plots found matching your criteria.\n"
            "Try adjusting your requirements.");
        return;
    }
    
    // Show listing view
    PlotListingView listingView(cityIndex, dataManager, this);
    if (listingView.exec() == QDialog::Accepted) {
        accept();
    }
}

void BuyFlowDialog::onSelectByIndex() {
    // Show all available plots
    PlotListingView listingView(cityIndex, dataManager, this);
    if (listingView.exec() == QDialog::Accepted) {
        accept();
    }
}
