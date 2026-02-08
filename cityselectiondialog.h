#ifndef CITYSELECTIONDIALOG_H
#define CITYSELECTIONDIALOG_H

#include <QDialog>
#include <QPushButton>

class CitySelectionDialog : public QDialog {
    Q_OBJECT
    
public:
    CitySelectionDialog(QWidget *parent = nullptr);
    int getSelectedCityIndex() const;
    
private:
    void setupUI();
    int selectedCityIndex;
    
private slots:
    void onCityButtonClicked(int index);
};

#endif // CITYSELECTIONDIALOG_H
