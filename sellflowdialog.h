#ifndef SELLFLOWDIALOG_H
#define SELLFLOWDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QRadioButton>
#include <QDoubleSpinBox>
#include <QComboBox>
#include "plotdatamanager.h"

class SellFlowDialog : public QDialog {
    Q_OBJECT
    
public:
    SellFlowDialog(int cityIndex, PlotDataManager *manager, QWidget *parent = nullptr);
    
private:
    void setupUI();
    
    int cityIndex;
    PlotDataManager *dataManager;
    
    // Form fields
    QRadioButton *residentialRadio;
    QRadioButton *commercialRadio;
    QDoubleSpinBox *sizeSpinBox;
    QComboBox *unitComboBox;
    QPlainTextEdit *addressEdit;
    QLineEdit *phoneEdit;
    QLineEdit *priceEdit;
    
private slots:
    void onSubmitPlot();
};

#endif // SELLFLOWDIALOG_H
