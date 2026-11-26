#ifndef GLOBALSUBJECT_H
#define GLOBALSUBJECT_H

#include "TSObserverPattern.h"
#include <list>
using namespace std;

class GlobalSubject : public TSSubject
{
public:
    ~GlobalSubject();
    static GlobalSubject* GetInstance();

    void Attach(TSObserver *observer) { observerList.push_back(observer); }
    void Detach(TSObserver *observer) { observerList.remove(observer); }
    void Notify(int message, void *param);

private:
    GlobalSubject();
    static GlobalSubject *instance;
    list<TSObserver *> observerList;

    class GarbageCollection
    {
    public:
        GarbageCollection() {}
        ~GarbageCollection()
        {
            if (instance != NULL)
            {
                delete instance;
                instance = NULL;
            }
        }
    };
    static GarbageCollection garbageCollection;
};

#endif // GLOBALSUBJECT_H
