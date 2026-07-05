#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QCheckBox>
#include <QPushButton>
#include <QVBoxLayout>

class SettingsDialog : public QDialog {
    Q_OBJECT
public:
    explicit SettingsDialog(bool currentLogState, QWidget* parent = nullptr);
    bool isLogEnabled() const;
    void setLogState(bool state);

signals:
    void settingsChanged();

private:
    QCheckBox* logCheckBox;
    QPushButton* saveButton;
};

#endif


