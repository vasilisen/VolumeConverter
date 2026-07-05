#include "mainwindow.h"
#include <QVBoxLayout>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QDateTime>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), saveToLog(true) {
    setWindowTitle("Volume <-> Weight Converter");

    settingsDlg = new SettingsDialog(saveToLog, this);
    connect(settingsDlg, &SettingsDialog::settingsChanged, this, &MainWindow::handleSettingsApplied);

    initUI();
    loadSettingsFromFile();
}

MainWindow::~MainWindow() {}

void MainWindow::initUI() {
    QMenu* menu = menuBar()->addMenu("Options");
    QAction* settingsAction = menu->addAction("Settings");
    QAction* clearLogAction = menu->addAction("Clear Log");

    connect(settingsAction, &QAction::triggered, this, &MainWindow::openSettings);
    connect(clearLogAction, &QAction::triggered, this, &MainWindow::clearLog);
    
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);

    mainLayout->addWidget(new QLabel("Enter numeric value (qint16):", this));

    inputField = new QLineEdit(this);
    mainLayout->addWidget(inputField);

    substances << "Water" << "Salt" << "Oil";
    densities << 1.0 << 2.16 << 0.92;

    mainLayout->addWidget(new QLabel("Select substance:", this));
    substanceListView = new QListView(this);
    listModel = new QStringListModel(substances, this);
    substanceListView->setModel(listModel);
    substanceListView->setCurrentIndex(listModel->index(0, 0));
    mainLayout->addWidget(substanceListView);

    mainLayout->addWidget(new QLabel("Conversion direction:", this));
    volToMassRadio = new QRadioButton("Volume (ml) -> Weight (g)", this);
    massToVolRadio = new QRadioButton("Weight (g) -> Volume (ml)", this);
    volToMassRadio->setChecked(true);
    mainLayout->addWidget(volToMassRadio);
    mainLayout->addWidget(massToVolRadio);

    QPushButton* calcButton = new QPushButton("Calculate", this);
    mainLayout->addWidget(calcButton);
    connect(calcButton, &QPushButton::clicked, this, &MainWindow::handleCalculation);

    resultLabel = new QLabel("Result: ", this);
    resultLabel->setStyleSheet("font-weight: bold; font-size: 14px;");
    mainLayout->addWidget(resultLabel);
}

void MainWindow::handleCalculation() {
    QString inputText = inputField->text().trimmed();

    bool ok;
    qint16 rawValue = inputText.toShort(&ok);

    if (!ok || rawValue < 0) {
        QMessageBox::critical(this, "Input Error", "Invalid input! Enter a positive integer number (qint16).");
        return;
    }

    qreal value = static_cast<qreal>(rawValue);

    QModelIndex currentIndex = substanceListView->currentIndex();
    if (!currentIndex.isValid()) {
        QMessageBox::warning(this, "Selection Error", "Please select a substance.");
        return;
    }
    int substanceIdx = currentIndex.row();
    qreal density = densities.at(substanceIdx);

    qreal result = 0.0;
    QString unitFrom, unitTo;

    if (volToMassRadio->isChecked()) {
        result = value * density;
        unitFrom = "ml";
        unitTo = "g";
    }
    else {
        if (density <= 0.0) {
            QMessageBox::critical(this, "Error", "Division by zero! Density cannot be zero.");
            return;
        }
        result = value / density;
        unitFrom = "g";
        unitTo = "ml";
    }

    QString resultString = QString("Result: %1 %2").arg(result, 0, 'f', 2).arg(unitTo);
    resultLabel->setText(resultString);

    if (saveToLog) {
        QString logEntry = QString("[%1] %2: %3 %4 -> %5 %6")
            .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"))
            .arg(substances[substanceIdx])
            .arg(rawValue).arg(unitFrom)
            .arg(result, 0, 'f', 2).arg(unitTo);
        writeLog(logEntry);
    }
}

void MainWindow::openSettings() {
    settingsDlg->setLogState(saveToLog);
    settingsDlg->show();
}

void MainWindow::handleSettingsApplied() {
    saveToLog = settingsDlg->isLogEnabled();
    saveSettingsToFile();
}

void MainWindow::writeLog(const QString& text) {
    QFile file("log.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << text << "\n";
        file.close();
    }
}

void MainWindow::loadSettingsFromFile() {
    QFile file("settings.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        QString line = stream.readLine();
        if (line == "log_enabled=1") {
            saveToLog = true;
        }
        else if (line == "log_enabled=0") {
            saveToLog = false;
        }
        file.close();
    }
    if (settingsDlg) {
        settingsDlg->setLogState(saveToLog);
    }
}

void MainWindow::saveSettingsToFile() {
    QFile file("settings.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << (saveToLog ? "log_enabled=1" : "log_enabled=0") << "\n";
        file.close();
    }
}

void MainWindow::clearLog() {
    QFile file("log.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        file.close();
        QMessageBox::information(this, "Success", "Log file cleared.");
    }
}
