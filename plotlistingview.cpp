#include "plotlistingview.h"
#include "plotdetailsdialog.h"
#include "styles.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QMessageBox>
#include <QFont>

PlotListingView::PlotListingView(int cityIndex, PlotDataManager *manager, QWidget *parent)
    : QDialog(parent), cityIndex(cityIndex), selectedPlotIndex(-1), dataManager(manager) {
    setupUI();
    loadPlots();
}

void PlotListingView::setupUI() {
    setWindowTitle("Available Plots - " + PlotDataManager::getCityName(cityIndex));
    setGeometry(100, 100, 1000, 600);
    setStyleSheet(Styles::getFormStylesheet());
    
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);
    
    // Header
    QString cityName = PlotDataManager::getCityName(cityIndex);
    QLabel *headerLabel = new QLabel("Available Plots in " + cityName);
    QFont headerFont("Arial", 16, QFont::Bold);
    headerLabel->setFont(headerFont);
    headerLabel->setStyleSheet("color: #2C5F8D; margin-bottom: 10px;");
    mainLayout->addWidget(headerLabel);
    
    // Table widget
    plotTable = new QTableWidget(0, 5);
    plotTable->setHorizontalHeaderLabels({"Index", "Price (PKR)", "Size (Marla)", "Type", "Address"});
    plotTable->horizontalHeader()->setStretchLastSection(true);
    plotTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    plotTable->setSelectionMode(QAbstractItemView::SingleSelection);
    plotTable->setColumnWidth(0, 60);
    plotTable->setColumnWidth(1, 120);
    plotTable->setColumnWidth(2, 130);
    plotTable->setColumnWidth(3, 120);
    plotTable->setStyleSheet(Styles::getTableStylesheet());
    
    mainLayout->addWidget(plotTable);
    
    // Buttons
    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    buttonsLayout->addStretch();
    
    QPushButton *bookButton = new QPushButton("📍 Book Selected Plot");
    bookButton->setFont(QFont("Arial", 12, QFont::Bold));
    bookButton->setMinimumWidth(150);
    bookButton->setStyleSheet(Styles::getButtonStylesheet());
    
    QPushButton *cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    cancelButton->setFont(QFont("Arial", 12));
    cancelButton->setMinimumWidth(100);
    cancelButton->setStyleSheet(Styles::getButtonStylesheet());
    
    buttonsLayout->addWidget(bookButton);
    buttonsLayout->addWidget(cancelButton);
    
    mainLayout->addLayout(buttonsLayout);
    
    connect(bookButton, &QPushButton::clicked, this, &PlotListingView::onBookButtonClicked);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    connect(plotTable, &QTableWidget::cellClicked, this, &PlotListingView::onPlotSelected);
}

void PlotListingView::loadPlots() {
    plotTable->setRowCount(0);
    
    int rowCount = 0;
    for (int i = 0; i < dataManager->getPlotCountInCity(cityIndex); i++) {
        if (dataManager->isPlotAvailable(cityIndex, i)) {
            PlotInfo plot = dataManager->getPlotDetails(cityIndex, i);
            
            plotTable->insertRow(rowCount);
            
            QTableWidgetItem *indexItem = new QTableWidgetItem(QString::number(i + 1));
            indexItem->setFlags(indexItem->flags() & ~Qt::ItemIsEditable);
            plotTable->setItem(rowCount, 0, indexItem);
            
            QTableWidgetItem *priceItem = new QTableWidgetItem(QString::number(plot.sellerPrice));
            priceItem->setFlags(priceItem->flags() & ~Qt::ItemIsEditable);
            plotTable->setItem(rowCount, 1, priceItem);
            
            QTableWidgetItem *sizeItem = new QTableWidgetItem(QString::number(plot.sizeOfPlot, 'f', 1));
            sizeItem->setFlags(sizeItem->flags() & ~Qt::ItemIsEditable);
            plotTable->setItem(rowCount, 2, sizeItem);
            
            QString typeStr = (plot.typeOfPlot == 1) ? "Residential" : "Commercial";
            QTableWidgetItem *typeItem = new QTableWidgetItem(typeStr);
            typeItem->setFlags(typeItem->flags() & ~Qt::ItemIsEditable);
            plotTable->setItem(rowCount, 3, typeItem);
            
            QTableWidgetItem *addressItem = new QTableWidgetItem(plot.address);
            addressItem->setFlags(addressItem->flags() & ~Qt::ItemIsEditable);
            plotTable->setItem(rowCount, 4, addressItem);
            
            rowCount++;
        }
    }
    
    if (rowCount == 0) {
        QTableWidgetItem *noDataItem = new QTableWidgetItem("No plots available in this city");
        plotTable->insertRow(0);
        plotTable->setItem(0, 0, noDataItem);
    }
}

void PlotListingView::onPlotSelected(int row, int column) {
    (void)column;
    
    QTableWidgetItem *indexItem = plotTable->item(row, 0);
    if (indexItem) {
        bool ok;
        selectedPlotIndex = indexItem->text().toInt(&ok) - 1;
    }
}

void PlotListingView::onBookButtonClicked() {
    if (selectedPlotIndex < 0) {
        QMessageBox::warning(this, "No Selection", "Please select a plot first.");
        return;
    }
    
    PlotInfo plot = dataManager->getPlotDetails(cityIndex, selectedPlotIndex);
    
    PlotDetailsDialog detailsDialog(cityIndex, selectedPlotIndex, plot, dataManager, this);
    if (detailsDialog.exec() == QDialog::Accepted) {
        accept();
    }
}

int PlotListingView::getSelectedPlotIndex() const {
    return selectedPlotIndex;
}
