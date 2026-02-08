#ifndef PLOTLISTINGVIEW_H
#define PLOTLISTINGVIEW_H

#include <QDialog>
#include <QTableWidget>
#include <QPushButton>
#include "plotdatamanager.h"

class PlotListingView : public QDialog {
    Q_OBJECT
    
public:
    PlotListingView(int cityIndex, PlotDataManager *manager, QWidget *parent = nullptr);
    int getSelectedPlotIndex() const;
    
signals:
    void plotSelected(int plotIndex);
    
private:
    void setupUI();
    void loadPlots();
    
    int cityIndex;
    int selectedPlotIndex;
    PlotDataManager *dataManager;
    QTableWidget *plotTable;
    
private slots:
    void onPlotSelected(int row, int column);
    void onBookButtonClicked();
};

#endif // PLOTLISTINGVIEW_H
