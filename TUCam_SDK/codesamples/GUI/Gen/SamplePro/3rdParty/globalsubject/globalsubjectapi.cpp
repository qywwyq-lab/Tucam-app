#include "globalsubjectapi.h"
#include "globalsubject.h"

void GlobalAttachObserver(TSObserver *observer)
{
    GlobalSubject::GetInstance()->Attach(observer);
}
void GlobalDetachObserver(TSObserver *observer)
{
    GlobalSubject::GetInstance()->Detach(observer);

}
void GlobalNotifyObserver(int message, void *param)
{
    GlobalSubject::GetInstance()->Notify(message, param);
}
