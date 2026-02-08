#include "sellflowdialog.h"
#include "styles.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QFont>
#include <QIntValidator>

SellFlowDialog::SellFlowDialog(int cityIndex, PlotDataManager *manager, QWidget *parent)
    : QDialog(parent), cityIndex(cityIndex), dataManager(manager) {
    setupUI();
}

void SellFlowDialog::setupUI() {
    setWindowTitle("Sell a Plot - " + PlotDataManager::getCityName(cityIndex));
    setGeometry(100, 100, 600, 700);
    setStyleSheet(Styles::getFormStylesheet());
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(10);
    
    // Header
    QLabel *headerLabel = new QLabel("List Your Plot for Sale");
    QFont headerFont("Arial", 14, QFont::Bold);
    headerLabel->setFont(headerFont);
    headerLabel->setStyleSheet("color: #2C5F8D; margin-bottom: 15px;");
    mainLayout->addWidget(headerLabel);
    
    // Plot Type
    QLabel *typeLabel = new QLabel("Plot Type: *");
    typeLabel->setFont(QFont("Arial", 11, QFont::Bold));
    residentialRadio = new QRadioButton("Residential");
    commercialRadio = new QRadioButton("Commercial");
    residentialRadio->setChecked(true);
    QHBoxLayout *typeLayout = new QHBoxLayout();
    typeLayout->addWidget(residentialRadio);
    typeLayout->addWidget(commercialRadio);
    typeLayout->addStretch();
    mainLayout->addWidget(typeLabel);
    mainLayout->addLayout(typeLayout);
    
    // Size
    QLabel *sizeLabel = new QLabel("Plot Size: *");
    sizeLabel->setFont(QFont("Arial", 11, QFont::Bold));
    QHBoxLayout *sizeLayout = new QHBoxLayout();
    sizeSpinBox = new QDoubleSpinBox();
    sizeSpinBox->setMinimum(0.1);
    sizeSpinBox->setMaximum(10000);
    sizeSpinBox->setValue(5.0);
    sizeSpinBox->setDecimals(2);
    sizeSpinBox->setSuffix(" ");
    unitComboBox = new QComboBox();
    unitComboBox->addItems({"Marla", "Kanal"});
    sizeLayout->addWidget(sizeSpinBox);
    sizeLayout->addWidget(unitComboBox);
    sizeLayout->addStretch();
    mainLayout->addWidget(sizeLabel);
    mainLayout->addLayout(sizeLayout);
    
    // Address
    QLabel *addressLabel = new QLabel("Detailed Address: *");
    addressLabel->setFont(QFont("Arial", 11, QFont::Bold));
    addressEdit = new QPlainTextEdit();
    addressEdit->setPlaceholderText("Enter the complete address of your plot...");
    addressEdit->setMinimumHeight(70);
    mainLayout->addWidget(addressLabel);
    mainLayout->addWidget(addressEdit);
    
    // Phone Number
    QLabel *phoneLabel = new QLabel("Seller Phone Number: *");
    phoneLabel->setFont(QFont("Arial", 11, QFont::Bold));
    phoneEdit = new QLineEdit();
    phoneEdit->setPlaceholderText("e.g., +92300123456");
    mainLayout->addWidget(phoneLabel);
    mainLayout->addWidget(phoneEdit);
    
    // Price
    QLabel *priceLabel = new QLabel("Asking Price (PKR): *");
    priceLabel->setFont(QFont("Arial", 11, QFont::Bold));
    priceEdit = new QLineEdit();
    priceEdit->setPlaceholderText("e.g., 5000000");
    priceEdit->setValidator(new QIntValidator(0, 1000000000, this));
    mainLayout->addWidget(priceLabel);
    mainLayout->addWidget(priceEdit);
    
    mainLayout->addSpacing(20);
    
    // Buttons
    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch();
    
    QPushButton *submitButton = new QPushButton("✓ List Plot for Sale");
    submitButton->setObjectName("successButton");
    submitButton->setFont(QFont("Arial", 12, QFont::Bold));
    submitButton->setMinimumWidth(150);
    submitButton->setStyleSheet(Styles::getButtonStylesheet());
    
    QPushButton *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    cancelButton->setFont(QFont("Arial", 11));
    cancelButton->setMinimumWidth(100);
    cancelButton->setStyleSheet(Styles::getButtonStylesheet());
    
    buttonsLayout->addWidget(submitButton);
    buttonsLayout->addWidget(cancelButton);
    
    mainLayout->addLayout(buttonsLayout);
    mainLayout->addStretch();
    
    connect(submitButton, &QPushButton::clicked, this, &SellFlowDialog::onSubmitPlot);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void SellFlowDialog::onSubmitPlot() {
    // Validation
    if (addressEdit->toPlainText().trim().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter an address.");
        return;
    }
    
    if (phoneEdit->text().trim().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter your phone number.");
        return;
    }
    
    if (priceEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter asking price.");
        return;
    }
    
    long long price = priceEdit->text().toLongLong();
    if (price <= 0) {
        QMessageBox::warning(this, "Validation Error", "Price must be a positive number.");
        return;
    }
    
    // Create plot info
    PlotInfo newPlot;
    newPlot.typeOfPlot = residentialRadio->isChecked() ? 1 : 2;
    
    double size = sizeSpinBox->value();
    char unit = (unitComboBox->currentIndex() == 0) ? 'm' : 'k';
    newPlot.sizeOfPlot = PlotDataManager::convertToMarla(size, unit);
    
    newPlot.address = addressEdit->toPlainText();
    newPlot.phone = phoneEdit->text();
    newPlot.sellerPrice = price;
    newPlot.available = true;
    
    // Add plot
    if (dataManager->addSellingPlot(cityIndex, newPlot) == 0) {
        QMessageBox::information(this, "Success",
            "🎉 Your plot has been successfully listed!\n\n"
            "It's now visible to potential buyers.");
        accept();
    } else {
        QMessageBox::warning(this, "Error", "Could not add plot. Please try again.");
    }
}
