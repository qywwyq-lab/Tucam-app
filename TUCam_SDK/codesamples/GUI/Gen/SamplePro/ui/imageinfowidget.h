#ifndef IMAGEINFOWIDGET_H
#define IMAGEINFOWIDGET_H

#include <QFrame>
#include "globalsubjectapi.h"

namespace Ui {
class ImageInfoWidget;
}

class ImageInfoWidget : public QFrame, public TSObserver
{
    Q_OBJECT

public:
    explicit ImageInfoWidget(QWidget *parent = 0);
    ~ImageInfoWidget();

    void UpdateObserver(int message, void *param);
    void ConnectWithImageDrawView(QObject *view);

signals:

private slots:
    void slotUpdateMousePosition(const QPointF &pos);
    void slotUpdateImageGrayValueInfo();
    void slotUpdateImageSize(const QSize &size);
    void slotUpdateZoomPercentage(double percentage);

private:
    Ui::ImageInfoWidget *ui;
    void UpdatePixelRGBValue();

    void UpdateUI();
};

#endif // IMAGEINFOWIDGET_H
