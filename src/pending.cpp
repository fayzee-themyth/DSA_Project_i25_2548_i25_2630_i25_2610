#include "pending.h"

void Pending::drain(DynArray<PendingKey>& out)
{
    while (!heap.isEmpty())
        out.push_back(heap.pop());
}

void Pending::refill(DynArray<PendingKey>& keys)
{
    for (int i = 0; i < keys.size(); i++)
        heap.push(keys[i]);
}

void Pending::push(int reqId, int urgency, int reportTime)
{
    heap.push(PendingKey(urgency, reportTime, reqId));   
}

bool Pending::pop(PendingKey& out)
{
    if (heap.isEmpty()) return false;
    out = heap.pop();
    return true;
}

void Pending::defer(PendingKey k)
{
    deferred.push_back(k);
}

void Pending::requeueDeferred()
{
    for (int i = 0; i < deferred.size(); i++)
        heap.push(deferred[i]);
    while (deferred.size() > 0)
        deferred.pop_back();          
}

void Pending::onUrgencyChanged(int reqId, int newUrgency)
{
    DynArray<PendingKey> keys;
    drain(keys);
    for (int i = 0; i < keys.size(); i++)
    {
        if (keys[i].id == reqId)
            keys[i].urgency = newUrgency;
    }
    refill(keys);
}

void Pending::remove(int reqId)
{
    DynArray<PendingKey> keys;
    drain(keys);
    for (int i = 0; i < keys.size(); i++)
    {
        if (keys[i].id != reqId)
            heap.push(keys[i]);
    }
}

bool Pending::isEmpty()
{
    return heap.isEmpty();
}

int Pending::size()
{
    return heap.size();
}