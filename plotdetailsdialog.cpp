#include "plotdetailsdialog.h"
#include "styles.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QFont>

PlotDetailsDialog::PlotDetailsDialog(int cityIndex, int plotIndex, const PlotInfo &plot,
                                     PlotDataManager *manager, QWidget *parent)
    : QDialog(parent), cityIndex(cityIndex), plotIndex(plotIndex),
      plot(plot), dataManager(manager) {
    setupUI();
}

void PlotDetailsDialog::setupUI() {
    setWindowTitle("Plot Details - Confirmation");
    setGeometry(200, 200, 500, 400);
    setStyleSheet(Styles::getFormStylesheet());
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(20);
    
    // Title
    QLabel *titleLabel = new QLabel("📋 Plot Details");
    QFont titleFont("Arial", 18, QFont::Bold);
    titleLabel->setFont(titleFont);
    titleLabel->setStyleSheet("color: #2C5F8D;");
    mainLayout->addWidget(titleLabel);
    
    // Details grid
    QVBoxLayout *detailsLayout = new QVBoxLayout();
    detailsLayout->setSpacing(15);
    
    // Price
    QLabel *priceLabel = new QLabel("Price:");
    priceLabel->setFont(QFont("Arial", 11, QFont::Bold));
    QLabel *priceValue = new QLabel("PKR " + QString::number(plot.sellerPrice));
    priceValue->setFont(QFont("Arial", 12));
    priceValue->setStyleSheet("color: #E74C3C; font-weight: bold;");
    
    detailsLayout->addWidget(priceLabel);
    detailsLayout->addWidget(priceValue);
    detailsLayout->addSpacing(5);
    
    // Size
    QLabel *sizeLabel = new QLabel("Size:");
    sizeLabel->setFont(QFont("Arial", 11, QFont::Bold));
    double kanal = plot.sizeOfPlot / 20.0;
    QLabel *sizeValue = new QLabel(QString::number(plot.sizeOfPlot, 'f', 1) + " Marla (" + 
                                   QString::number(kanal, 'f', 2) + " Kanal)");
    sizeValue->setFont(QFont("Arial", 12));
    
    detailsLayout->addWidget(sizeLabel);
    detailsLayout->addWidget(sizeValue);
    detailsLayout->addSpacing(5);
    
    // Type
    QLabel *typeLabel = new QLabel("Type:");
    typeLabel->setFont(QFont("Arial", 11, QFont::Bold));
    QString typeStr = (plot.typeOfPlot == 1) ? "Residential" : "Commercial";
    QLabel *typeValue = new QLabel(typeStr);
    typeValue->setFont(QFont("Arial", 12));
    
    detailsLayout->addWidget(typeLabel);
    detailsLayout->addWidget(typeValue);
    detailsLayout->addSpacing(5);
    
    // Address
    QLabel *addressLabel = new QLabel("Address:");
    addressLabel->setFont(QFont("Arial", 11, QFont::Bold));
    QLabel *addressValue = new QLabel(plot.address);
    addressValue->setFont(QFont("Arial", 12));
    addressValue->setWordWrap(true);
    
    detailsLayout->addWidget(addressLabel);
    detailsLayout->addWidget(addressValue);
    detailsLayout->addSpacing(5);
    
    // Phone
    QLabel *phoneLabel = new QLabel("Seller Phone:");
    phoneLabel->setFont(QFont("Arial", 11, QFont::Bold));
    QLabel *phoneValue = new QLabel(plot.phone);
    phoneValue->setFont(QFont("Arial", 12));
    
    detailsLayout->addWidget(phoneLabel);
    detailsLayout->addWidget(phoneValue);
    
    mainLayout->addLayout(detailsLayout);
    
    // Confirmation question
    QLabel *confirmLabel = new QLabel("Do you want to confirm this booking?");
    confirmLabel->setFont(QFont("Arial", 12));
    confirmLabel->setStyleSheet("color: #2C5F8D; font-weight: bold; margin-top: 10px;");
    mainLayout->addWidget(confirmLabel);
    
    // Buttons
    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch();
    
    QPushButton *confirmButton = new QPushButton("✓ Confirm Booking");
    confirmButton->setObjectName("successButton");
    confirmButton->setFont(QFont("Arial", 11, QFont::Bold));
    confirmButton->setMinimumWidth(120);
    confirmButton->setStyleSheet(Styles::getButtonStylesheet());
    
    QPushButton *cancelButton = new QPushButton("✕ Cancel");
    cancelButton->setObjectName("cancelButton");
    cancelButton->setFont(QFont("Arial", 11));
    cancelButton->setMinimumWidth(100);
    cancelButton->setStyleSheet(Styles::getButtonStylesheet());
    
    buttonsLayout->addWidget(confirmButton);
    buttonsLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonsLayout);
    
    connect(confirmButton, &QPushButton::clicked, this, &PlotDetailsDialog::onConfirmBooking);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void PlotDetailsDialog::onConfirmBooking() {
    if (dataManager->confirmBooking(cityIndex, plotIndex)) {
        QMessageBox::information(this, "Success",
            "🎉 Plot successfully booked!\n\n"
            "You can now contact the seller at:\n" + plot.phone);
        accept();
    } else {
        QMessageBox::warning(this, "Error", "Could not book the plot. It may have been sold.");
        reject();
    }
}
