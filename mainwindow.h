#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>        
#include <QStringList>   
#include <QLineEdit>     
#include <QRadioButton> 
#include <QListView>    
#include <QStringListModel>
#include <QPushButton>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include "settingsdialog.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void handleCalculation();
    void openSettings();
    void clearLog();
    void handleSettingsApplied();

private:
    void initUI();
    void writeLog(const QString& text);
    void loadSettingsFromFile();
    void saveSettingsToFile();

    QLineEdit* inputField;
    QRadioButton* volToMassRadio;
    QRadioButton* massToVolRadio;
    QListView* substanceListView;
    QStringListModel* listModel;
    QLabel* resultLabel;

    bool saveToLog;
    QStringList substances;
    QList<qreal> densities;

    SettingsDialog* settingsDlg;
};

#endif
