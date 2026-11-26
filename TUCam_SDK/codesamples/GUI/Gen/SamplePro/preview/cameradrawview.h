#ifndef CAMERADRAWVIEW_H
#define CAMERADRAWVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include "TSObserverPattern.h"

class CameraDrawView : public QGraphicsView, public TSObserver
{
    Q_OBJECT
public:
    explicit CameraDrawView(QWidget *parent = 0);
    void SetImageViewGeometry();

    void UpdateObserver(int msgType, void *param);

signals:
    void sglMoveImage(const QPointF &point);
    void sglSetSliderPosition(const QPointF &point);
    void signalUpdateMousePosition(const QPointF &pos);
    void signalUpdateImageGrayValueInfo();
    void signalUpdateImageSize(const QSize &size);
    void signalUpdateZoomPercentage(double percentage);

public slots:
    void slotPaintPreview();
    void slotFitScale();

protected:
    void wheelEvent(QWheelEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);

private:
    QGraphicsScene *graphicsScene;
    bool isMouseDown;
    QPointF mousePressedPoint;
    float showScale;
    int width;
    int height;
};

#endif // CAMERADRAWVIEW_H
