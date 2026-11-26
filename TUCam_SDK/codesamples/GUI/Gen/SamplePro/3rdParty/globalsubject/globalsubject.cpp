#include "globalsubject.h"

GlobalSubject* GlobalSubject::instance = NULL;
GlobalSubject::GarbageCollection GlobalSubject::garbageCollection;

GlobalSubject::GlobalSubject()
{
}


GlobalSubject::~GlobalSubject()
{
}

GlobalSubject* GlobalSubject::GetInstance()
{
    if (instance == NULL)
    {
        instance = new GlobalSubject();
    }
    return instance;
}

void GlobalSubject::Notify(int message, void *param)
{
    list<TSObserver *>::iterator it = observerList.begin();

    for (; it != observerList.end(); ++it)
    {
        (*it)->UpdateObserver(message, param);
    }
}
