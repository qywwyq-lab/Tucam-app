#ifndef IMAGECOLORADJUSTMENT_H
#define IMAGECOLORADJUSTMENT_H

#include <QWidget>
#include "globalsubjectapi.h"

namespace Ui {
class ImageColorAdjustment;
}

class ImageColorAdjustment : public QWidget, public TSObserver
{
    Q_OBJECT

public:
    explicit ImageColorAdjustment(QWidget *parent = 0);
    ~ImageColorAdjustment();

    void UpdateObserver(int message, void *param);

private slots:
    void on_checkBoxAWB_clicked(bool checked);

private:
    Ui::ImageColorAdjustment *ui;

    void InitUI();
    void UpdateUI();
};

#endif // IMAGECOLORADJUSTMENT_H
