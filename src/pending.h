#ifndef PENDING_H
#define PENDING_H

#include "dynarray.h"
#include "minheap.h"
#include "sim_types.h"

/*
 this file contains the pending-request priority pool the order is following:
 Order: urgency HIGH->LOW, report_time EARLY->LATE, id LOW->HIGH.
*/
class Pending
{
    MinHeap<PendingKey> heap;
    DynArray<PendingKey> deferred;   

    void drain(DynArray<PendingKey>& out);
    void refill(DynArray<PendingKey>& keys);

public:
    void push(int reqId, int urgency, int reportTime);
    bool pop(PendingKey& out);       
    void defer(PendingKey k);      
    void requeueDeferred();      
    void onUrgencyChanged(int reqId, int newUrgency);
    void remove(int reqId);
    bool isEmpty();
    int  size();
};

#endif