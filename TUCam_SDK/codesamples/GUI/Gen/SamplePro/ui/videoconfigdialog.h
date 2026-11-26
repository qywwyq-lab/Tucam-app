#ifndef VIDEOCONFIGDIALOG_H
#define VIDEOCONFIGDIALOG_H

#include <QDialog>

namespace Ui {
class VideoConfigDialog;
}

class VideoConfigDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VideoConfigDialog(QWidget *parent = 0);
    ~VideoConfigDialog();

private slots:
    void on_comboBoxEncoder_currentIndexChanged(int index);

    void on_checkBoxPlayFPS_clicked(bool checked);

    void on_pushButtonOK_clicked();

    void on_spinBoxPlayFPS_valueChanged(double arg1);

private:
    Ui::VideoConfigDialog *ui;

    void SetBlockSignals(bool block);
    void UpdateUI();    
};

#endif // VIDEOCONFIGDIALOG_H
