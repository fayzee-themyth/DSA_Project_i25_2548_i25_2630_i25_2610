#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "type.h"
#include "dynarray.h"
#include <string>
using namespace std;

struct Location
{
    int id;
    string name;
    LocType type;
    bool stationUp;          // only matters when type is CHARGING
    DynArray<int> edges;     // ids of the connections touching this location

    Location()
    {
        id = -1;
        name = "";
        type = (LocType)JUNCTION;
        stationUp = true;
    }
    Location(int i, string n, LocType t)
    {
        id = i;
        name = n;
        type = t;
        stationUp = true;
    }
};

struct Connection
{
    int id;
    int a, b;                // ids of the two locations it joins
    int cost;
    bool blocked;

    Connection()
    {
        id = -1;
        a = -1;
        b = -1;
        cost = 0;
        blocked = false;
    }
    Connection(int i, int la, int lb, int c, bool bl)
    {
        id = i;
        a = la;
        b = lb;
        cost = c;
        blocked = bl;
    }
};

// =====================================================================
// Environment: routing & graph services over the GLOBAL locvec/convec.
// Contract frozen by team agreement  Bodies: P1, environment.cpp.
// Invariants:
//   - IDs are contiguous 1..n (loader enforces this).
//   - dist/prev are indexed BY LOCATION ID: size n+1, slot 0 unused.
//   - Roads are UNDIRECTED.
// =====================================================================
const int INF = 1000000000;  // unreachable; so INF + edge cost never overflows int (consider it +ve infinity)

class Environment
{
public:
    // Call EXACTLY ONCE after loadScenario(): fills Location.edges from convec.
    void build();

    // Performs a single-source shortest path search from the given location.
    void distancesFrom(int srcId, DynArray<int>& dist, DynArray<int>& prev,
                       bool ignoreBlocks = false) const;

    // Follows prev from fromId to the search root; clears path, then fills it
    // in TRAVEL order: fromId, ..., root. Returns total cost, -1 if unreachable.
    int pathTo(int fromId, const DynArray<int>& prev, DynArray<int>& path) const;

    // Minimum dist[] over CHARGING locations; onlyUp=true counts stationUp only.
    // Returns -1 if none. Caller converts -1 to reserve 0 (plan §13.5).
    int nearestChargerCost(const DynArray<int>& dist, bool onlyUp) const;

    // Cost of the road joining two neighbours (ignores the blocked flag).
    // -1 if no such connection exists.
    int edgeCost(int locA, int locB) const;

    // Event setters: flip flags on the GLOBAL convec/locvec so every later
    // search sees the change. Return false on an invalid id.
    bool setBlocked(int connId, bool blocked);
    bool setStationUp(int locId, bool up);
};

#endif