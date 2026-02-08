#ifndef BUYFLOWDIALOG_H
#define BUYFLOWDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QRadioButton>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QComboBox>
#include "plotdatamanager.h"

class BuyFlowDialog : public QDialog {
    Q_OBJECT
    
public:
    BuyFlowDialog(int cityIndex, PlotDataManager *manager, QWidget *parent = nullptr);
    
private:
    void setupUI();
    void setupBuyCriteriaForm();
    void setupIndexSelectionForm();
    
    int cityIndex;
    PlotDataManager *dataManager;
    
    // Form fields
    QLineEdit *maxPriceEdit;
    QRadioButton *residentialRadio;
    QRadioButton *commercialRadio;
    QDoubleSpinBox *sizeSpinBox;
    QComboBox *unitComboBox;
    
private slots:
    void onSearchByCriteria();
    void onSelectByIndex();
    void onCriteriaSearch();
};

#endif // BUYFLOWDIALOG_H
