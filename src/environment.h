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

// class Environment goes below this

#endif