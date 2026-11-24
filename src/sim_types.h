#ifndef SIM_TYPES_H
#define SIM_TYPES_H

#include "dynarray.h"


/* sim_types.h contains  private types for the simulation core.
 this is Declarations only. The two helpers will be  defined in sim_types.cpp.
 as we already know that INF lives in environment.h so no need to redefine it here.*/


// ---- PendingKey: one entry of the pending-request MinHeap ----------
// Best first: urgency HIGH->LOW, then report_time EARLY->LATE, then id LOW->HIGH.
// MinHeap pops the "smallest" via operator<, so BETTER must mean SMALLER.
struct PendingKey
{
    int urgency;
    int reportTime;
    int id;

    PendingKey() { urgency = 0; reportTime = 0; id = -1; }
    PendingKey(int u, int rt, int i) { urgency = u; reportTime = rt; id = i; }

    bool operator<(const PendingKey& o) const
    {
        if (urgency != o.urgency)       return urgency > o.urgency;
        if (reportTime != o.reportTime) return reportTime < o.reportTime;
        return id < o.id;
    }
};

// ---- Robot state codes: must match Robot::state(int) in robot.cpp --
const int RS_AVAILABLE   = 1;
const int RS_TRAVELLING  = 2;
const int RS_PERFORMING  = 3;
const int RS_RETURNING   = 4;
const int RS_RECHARGING  = 5;
const int RS_UNAVAILABLE = 6;  

//  Why a request permanently failed 
const int FR_NONE              = 0;
const int FR_NO_CAPABLE_ROBOT  = 1;   
const int FR_ENERGY_INFEASIBLE = 2;   
const int FR_UNREACHABLE       = 3;   


const char* stateName(int s);
const char* failReasonName(int r);


// Motion: per-robot movement/work state
// Routes of robots are in  Simulation where it has one Queue<int>* per robot.
struct Motion
{
    int state;           
    int nextLoc;          // destination of the edge being travelled; -1 = at a location
    int edgeRemaining;    // cost units left on the current edge
    int lastLocLeft;      
    int assignedRequest;  // request id; -1 = none
    int workRemaining;    // duration steps left while Performing
    int targetCharger;    // charger location while Returning/Recharging; -1 = none

    Motion()
    {
        state = RS_AVAILABLE;
        nextLoc = -1;
        edgeRemaining = 0;
        lastLocLeft = -1;
        assignedRequest = -1;
        workRemaining = 0;
        targetCharger = -1;
    }
};

//  Counters 
struct Counters
{
    int completed;
    int failedF1, failedF2, failedF3;
    int conflicts;        // requests that had >= 2 eligible robots
    int reassignments;    // requests sent back to PENDING after assignment
    long long totalDistance;
    long long batteryConsumed;
    long long batteryRecharged;
    long long sumResponseTime;    // report -> completion
    int maxResponseTime;
    long long sumAssignTime;      // report -> assignment
    int maxAssignTime;
    DynArray<int> busySteps;      // per robot, index = robotId - 1; sized at init

    Counters()
    {
        completed = 0;
        failedF1 = failedF2 = failedF3 = 0;
        conflicts = 0;
        reassignments = 0;
        totalDistance = 0;
        batteryConsumed = 0;
        batteryRecharged = 0;
        sumResponseTime = 0;
        maxResponseTime = 0;
        sumAssignTime = 0;
        maxAssignTime = 0;
    }
};

#endif