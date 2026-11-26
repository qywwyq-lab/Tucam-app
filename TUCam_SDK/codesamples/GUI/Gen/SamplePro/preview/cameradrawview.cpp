#include "cameradrawview.h"
#include <QBrush>
#include <QMouseEvent>
#include "globalsubjectapi.h"
#include "cameramanager.h"
#include "previewmanager.h"

CameraDrawView::CameraDrawView(QWidget *parent) :
    QGraphicsView(parent),
    isMouseDown(false),
    showScale(1),
    width(800),
    height(601)
{
    graphicsScene = new QGraphicsScene(this);
    setScene(graphicsScene);
    setMouseTracking(true);
    graphicsScene->setSceneRect(0, 0, width, height);
    setStyleSheet("border: 0px;");
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    GlobalAttachObserver(this);
    connect(PreviewManager::GetInstance(), SIGNAL(signalPaintPreview()), this, SLOT(slotPaintPreview()));
}

void CameraDrawView::SetImageViewGeometry()
{
    QSize imageSize = graphicsScene->backgroundBrush().textureImage().size();//. image.size();
    float showScaling = showScale;
    setFixedWidth(imageSize.width() * showScaling);
    setFixedHeight(imageSize.height() * showScaling);
//  qDebug("%f %f %f", showScaling, imageSize.width() * showScaling, imageSize.height() * showScaling);
}

void CameraDrawView::wheelEvent(QWheelEvent *event)
{
    float oldZoomNum = showScale;

    QPointF mouseFramePos = ((QGraphicsView *)(graphicsScene->parent()))->mapToParent(event->pos());
    QPointF mouseScenePos = ((QGraphicsView *)(graphicsScene->parent()))->mapToScene(event->pos());

    if (event->delta() > 0)
    {
        showScale *= 2;
        if (showScale > 16)
        {
            showScale = 16;
        }
    }
    else
    {
        showScale /= 2;
        if (showScale < 0.0625) // 0.125
        {
            showScale = 0.0625;
        }
    }
    if (showScale >= 1)
    {
        showScale = (int)showScale;
    }

    QSizeF size = ((QGraphicsView *)(graphicsScene->parent()))->sceneRect().size();
    mouseScenePos.setX(mouseScenePos.x() / size.width());
    mouseScenePos.setY(mouseScenePos.y() / size.height());

    SetImageViewGeometry();

    double scaleNum = showScale / oldZoomNum;
    scale(scaleNum, scaleNum);

    mouseScenePos.setX(mouseScenePos.x() * this->size().width());
    mouseScenePos.setY(mouseScenePos.y() * (this->size().height() - 0));

    emit sglSetSliderPosition(mouseScenePos - mouseFramePos);
    emit signalUpdateZoomPercentage(showScale);
}

void CameraDrawView::mousePressEvent(QMouseEvent *event)
{
    mousePressedPoint = ((QGraphicsView *)(graphicsScene->parent()))->mapToParent(event->pos());
    isMouseDown = true;
}

void CameraDrawView::mouseMoveEvent(QMouseEvent *event)
{
    if (isMouseDown)
    {
        QPointF movePoint = ((QGraphicsView *)(graphicsScene->parent()))->mapToParent(event->pos());
        QPointF moveDistPt = movePoint - mousePressedPoint;

        emit sglMoveImage(moveDistPt);
        mousePressedPoint = movePoint;
    }
    QSize imageSize = graphicsScene->backgroundBrush().textureImage().size();
    QPointF movePoint = ((QGraphicsView *)(graphicsScene->parent()))->mapToScene(event->pos());
    if (movePoint.x() >= 0 && movePoint.x() < imageSize.width() && movePoint.y() >= 0 && movePoint.y() < imageSize.height())
    {
        emit signalUpdateMousePosition(movePoint);
    }

    PreviewManager::GetInstance()->GetImageInfoManager()->SetMousePosition(movePoint.x(), movePoint.y());
    emit signalUpdateImageGrayValueInfo();
}

void CameraDrawView::mouseReleaseEvent(QMouseEvent *event)
{
    isMouseDown = false;
}

void CameraDrawView::UpdateObserver(int msgType, void *param)
{
    if (msgType == MESSAGE_PREVIEW_FIT)
    {
        slotFitScale();
    }
}

void CameraDrawView::slotPaintPreview()
{
    if (NULL == PreviewManager::GetInstance())
    {
        return;
    }

    //auto st = std::chrono::high_resolution_clock::now();

    QSize imageSize;
    PreviewManager::GetInstance()->DoPreviewLock();
    graphicsScene->setBackgroundBrush(PreviewManager::GetInstance()->GetPreviewBrush());
    imageSize = graphicsScene->backgroundBrush().textureImage().size();
    PreviewManager::GetInstance()->DoPreviewUnlock();

    if (width != imageSize.width() || height != imageSize.height())
    {
        width = imageSize.width();
        height = imageSize.height();
        graphicsScene->setSceneRect(0, 0, width, height);
        scale(1 / showScale, 1 / showScale);
        setFixedSize(imageSize);
        showScale = 1;
        emit signalUpdateZoomPercentage(showScale);
        emit signalUpdateImageSize(imageSize);
    }

    //auto end = std::chrono::high_resolution_clock::now();
    //auto dura = std::chrono::duration_cast<std::chrono::milliseconds>(end - st);
    //printf("slotPaintPreview: %ld\n", dura.count());
}

void CameraDrawView::slotFitScale()
{
    float fScaleOld = showScale;
    float fScaleNew = 1.0f;

    QSize winSize = this->parentWidget()->parentWidget()->size();
    QSize imgSize = graphicsScene->backgroundBrush().textureImage().size();

    if (winSize.width() < imgSize.width() || winSize.height() < imgSize.height())
    {
        float fWScale = (winSize.width() - 2)  * 1.0f / imgSize.width();
        float fHScale = (winSize.height() - 2) * 1.0f / imgSize.height();

        fScaleNew = (fWScale > fHScale ? fHScale : fWScale);
    }

    showScale = fScaleNew;
    SetImageViewGeometry();
    double scaleNum = showScale / fScaleOld;
    scale(scaleNum, scaleNum);

    emit signalUpdateZoomPercentage(showScale);
}
