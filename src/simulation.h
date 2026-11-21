#ifndef SIMULATION_H
#define SIMULATION_H

#include <iostream>
#include "type.h"
#include "dynarray.h"
#include "queue.h"
#include "sim_types.h"
#include "simlog.h"
using namespace std;

class Environment;
class Coordinator;

/*
 Simulation - it Owns the clock, cursors, motion state, routes,
 fail reasons, counters and the log.
 Step order: events then new requests then assignment then movement then work/recharge then log
 Routes are OWNED here: one Queue<int> per robot,
 deleted in ~Simulation().
*/
class Simulation
{
    int time;              // current tick; 1 tick = 1 time unit
    int eventCursor;       // next event to apply in the time-sorted list
    int lastUnblockTime;   // largest UNBLOCK time, -1 if none 

    Environment* env;      
    Coordinator* coord;    

    SimLog log;
    Counters counters;

    DynArray<Motion> motion;        
    DynArray<Queue<int>*> routes;   
    DynArray<int> failReason;      
    DynArray<int> dist;       
    DynArray<int> prev;       
    DynArray<int> path;            

    // the five phases
    // can call them out of sequence
    void applyEvents();
    void admitRequests();
    void assignRequests();
    void moveRobots();
    void workAndRecharge();

    // helpers
    void releaseRequest(int reqId, int robotId);  // the ONE release path
    void startEdge(int robotIndex);               // dequeue next hop
    bool routeStillValid(int robotIndex);         // block check at a node

public:
    Simulation();
    ~Simulation();                     // deletes every route Queue once

    bool init(Environment* e);         // size arrays, sort events, cursors
    void step();                       // one tick
    void runAll();                     // loop until isFinished()
    bool isFinished();

    void setStream(ostream& s);        // console or record file
    int getTime();
    Counters& getCounters();           // live reference for stats

    void printRobots();                
    void printRequests();
    void printEnvironment();
};

#endif