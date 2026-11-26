#ifndef TYPE_H
#define TYPE_H

#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include "dynarray.h"
#include "robot.h"
#include "request.h"
using namespace std;

//  parser declarations
bool robotparser(ifstream &file, int num);
bool locationparser(ifstream &file, int num);
bool connectionparser(ifstream &file, int num);
bool Paramparser(stringstream &line);
bool requestparser(ifstream &file, int num);
bool eventparser(ifstream &file, int num);

//  location types
const int JUNCTION = 0;
const int BUILDING = 1;
const int HOSPITAL = 2;
const int DEPOT = 3;
const int CHARGING = 4;
const int COMMAND = 5;

//  event types
const int EV_BLOCK = 0;
const int EV_UNBLOCK = 1;
const int EV_STATION_DOWN = 2;
const int EV_STATION_UP = 3;
const int EV_SET_URGENCY = 4;
const int EV_ROBOT_OFFLINE = 5;
const int EV_ROBOT_ONLINE = 6;

struct Event
{
    int time;
    int type; // one of the EV_ values above
    int arg1; // connection / location / request / robot id
    int arg2; // new urgency for SET_URGENCY, else -1

    Event()
    {
        time = 0;
        type = EV_BLOCK;
        arg1 = -1;
        arg2 = -1;
    }
    Event(int t, int ty, int a1, int a2)
    {
        time = t;
        type = ty;
        arg1 = a1;
        arg2 = a2;
    }
};

// global scenario data
struct Location; // full definition in environment.h
struct Connection;

extern DynArray<Location> locvec;
extern DynArray<Connection> convec;
extern DynArray<Robot> robvec;
extern DynArray<Request> reqvec;
extern DynArray<Event> Eventvec;

extern int max_steps;
extern int speed;
extern int battery_per_cost_unit;
extern int battery_per_work_step;
extern int recharge_per_step;

#endif