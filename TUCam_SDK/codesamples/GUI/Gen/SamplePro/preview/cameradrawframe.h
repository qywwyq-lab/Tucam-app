#ifndef CAMERADRAWFRAME_H
#define CAMERADRAWFRAME_H

#include <QScrollArea>
#include "cameradrawview.h"
#include "imageinfowidget.h"

class CameraDrawFrame : public QScrollArea
{
    Q_OBJECT
public:
    explicit CameraDrawFrame(QWidget *parent = 0);

signals:

public slots:
    void slotMoveImage(const QPointF &point);
    void slotSetSliderPosition(const QPointF &point);

protected:
    void resizeEvent(QResizeEvent *event);

private:
    CameraDrawView *cameraDrawView;
    ImageInfoWidget *imageInfoWidget;
};

#endif // CAMERADRAWFRAME_H
