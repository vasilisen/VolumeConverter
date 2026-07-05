#include "settingsdialog.h"

SettingsDialog::SettingsDialog(bool currentLogState, QWidget* parent) : QDialog(parent) {
    setWindowTitle("Project Settings");
    setModal(false); 

    logCheckBox = new QCheckBox("Write operation history to log.txt", this);
    logCheckBox->setChecked(currentLogState);

    saveButton = new QPushButton("Apply", this);

    connect(saveButton, &QPushButton::clicked, this, [this]() {
        emit settingsChanged();
        this->hide();
        });

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(logCheckBox);
    layout->addWidget(saveButton);
}

bool SettingsDialog::isLogEnabled() const {
    return logCheckBox->isChecked();
}

void SettingsDialog::setLogState(bool state) {
    logCheckBox->setChecked(state);
}

