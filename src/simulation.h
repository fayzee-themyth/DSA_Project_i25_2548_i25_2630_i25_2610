#ifndef SIMULATION_H
#define SIMULATION_H

#include <iostream>
#include "type.h"
#include "dynarray.h"
#include "queue.h"
#include "sim_types.h"
#include "sim_rules.h"
#include "simlog.h"
#include "pending.h"
using namespace std;

class Environment;

/*
 Simulation contains the main simulation loop and all the state of the simulation.
  flow of simluation:  events -> new requests -> assignment -> movement -> work/recharge
 Routes OWNED here: one Queue<int> per robot
*/
class Simulation
{
    int time;
    int eventCursor;
    int lastUnblockTime;

    Environment *env;

    SimLog log;
    Counters counters;
    Pending pending;

    DynArray<Motion> motion;
    DynArray<Queue<int> *> routes;
    DynArray<int> failReason;
    DynArray<bool> offline;
    DynArray<bool> wantCharge;      // battery-only rejection happened
    DynArray<int> dist, prev, path; // reusable search buffers

    void applyEvents();
    void admitRequests();
    void assignRequests();
    void moveRobots();
    void workAndRecharge();
    void releaseRequest(int reqId, int robotId);
    void markFailed(int reqIndex, int reason);
    void sendToCharger(int robotIndex);
    bool rebuildRoute(int robotIndex, int targetLoc, bool logAsReroute = true);
    void setState(int robotIndex, int newState);

public:
    Simulation();
    ~Simulation();

    bool init(Environment *e);
    void step();
    void runAll();
    bool isFinished();

    void setStream(ostream &s);
    int getTime();
    Counters &getCounters();

    void printSummary();
    void printRobots();
    void printRequests();
    void printEnvironment();
};

#endif