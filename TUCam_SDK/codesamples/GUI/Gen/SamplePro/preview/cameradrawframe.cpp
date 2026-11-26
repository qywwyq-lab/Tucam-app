#include "cameradrawframe.h"
#include <QScrollBar>


CameraDrawFrame::CameraDrawFrame(QWidget *parent) : QScrollArea(parent)
{
    cameraDrawView = new CameraDrawView(this);
    setWidget(cameraDrawView);
    connect(cameraDrawView, SIGNAL(sglMoveImage(QPointF)), this, SLOT(slotMoveImage(QPointF)));
    connect(cameraDrawView, SIGNAL(sglSetSliderPosition(QPointF)), this, SLOT(slotSetSliderPosition(QPointF)));

    imageInfoWidget = new ImageInfoWidget(this);
    imageInfoWidget->move(1, 1);
    imageInfoWidget->ConnectWithImageDrawView(cameraDrawView);
}

void CameraDrawFrame::resizeEvent(QResizeEvent *)
{
    setAlignment(Qt::AlignHCenter | Qt::AlignVCenter);
}

void CameraDrawFrame::slotMoveImage(const QPointF &point)
{
    double moveDist = horizontalScrollBar()->sliderPosition() - point.x();
    horizontalScrollBar()->setSliderPosition(moveDist);

    moveDist = verticalScrollBar()->sliderPosition() - point.y();
    verticalScrollBar()->setSliderPosition(moveDist);
}

void CameraDrawFrame::slotSetSliderPosition(const QPointF &point)
{
    int oldVertSliderPos = verticalScrollBar()->sliderPosition();

    horizontalScrollBar()->setSliderPosition(point.x());

    if (oldVertSliderPos < point.y())
        verticalScrollBar()->setSliderPosition(point.y() + 60);
    else
        verticalScrollBar()->setSliderPosition(point.y() - 60);
}
