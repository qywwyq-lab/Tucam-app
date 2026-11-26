#ifndef FRAMECOUNTCALCULATEMANAGER_H
#define FRAMECOUNTCALCULATEMANAGER_H

#include <QObject>

class FrameCountCalculateManager : public QObject
{
    Q_OBJECT
public:
    static FrameCountCalculateManager *GetInstance();

    void ResetFrameCount();
    void UpdateFrameCount();
    uint GetFrameCount() {return framecount; }

private:
    FrameCountCalculateManager();
    static FrameCountCalculateManager *instance;

    uint framecount;
};

#endif // FRAMECOUNTCALCULATEMANAGER_H
