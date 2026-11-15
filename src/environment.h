#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "dynarray.h"
#include "minheap.h"

const int INF = 1000000000;   // "no route yet"

struct Location
{
    int id;
    bool charger;          // true for CHARGING locations
    bool stationUp;        // false while the station is down
    DynArray<int> roads;   // indices of connections touching this location
};

struct Connection
{
    int id;
    int a;                 // location index
    int b;                 // location index
    int cost;
    bool blocked;
};

// One entry in the Dijkstra priority queue
struct Item
{
    int dist;
    int loc;               // location index

    bool operator<(const Item& other) const
    {
        if (dist != other.dist)
            return dist < other.dist;
        return loc < other.loc;    // lower index first on ties
    }
};

class Environment
{
private:
    DynArray<Location> locs;
    DynArray<Connection> conns;
    DynArray<int> idToIndex;       // location ID -> index in locs, or -1
    DynArray<int> connIdToIndex;   // connection ID -> index in conns, or -1

    static int lookup(const DynArray<int>& table, int id);
    static void setSlot(DynArray<int>& table, int id, int value);

    int findLocation(int id) const;

    void relax(int u, DynArray<int>& dist, DynArray<int>& prev, MinHeap<Item>* pq);
    void runSearch(int src, int target, bool useHeap,
                   DynArray<int>& dist, DynArray<int>& prev);
    void buildPath(int target, const DynArray<int>& prev, DynArray<int>& path);

public:
    bool addLocation(int id, bool charger);
    bool addConnection(int id, int a, int b, int cost);
    bool setBlocked(int connId, bool blocked);
    bool setStationUp(int locId, bool up);

    // Returns the total cost, or -1 if there is no route.
    // path receives the location IDs from start to end.
    // useHeap = false uses the linear scan, true uses the heap.
    int shortestPath(int fromId, int toId, DynArray<int>& path, bool useHeap);

    // Returns the ID of the nearest working charger, or -1 if none.
    int nearestCharger(int fromId, DynArray<int>& path);
};

#endif