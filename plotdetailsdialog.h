#ifndef PLOTDETAILSDIALOG_H
#define PLOTDETAILSDIALOG_H

#include <QDialog>
#include "plotdatamanager.h"

class PlotDetailsDialog : public QDialog {
    Q_OBJECT
    
public:
    PlotDetailsDialog(int cityIndex, int plotIndex, const PlotInfo &plot,
                      PlotDataManager *manager, QWidget *parent = nullptr);
    
private:
    void setupUI();
    
    int cityIndex;
    int plotIndex;
    PlotInfo plot;
    PlotDataManager *dataManager;
    
private slots:
    void onConfirmBooking();
};

#endif // PLOTDETAILSDIALOG_H
