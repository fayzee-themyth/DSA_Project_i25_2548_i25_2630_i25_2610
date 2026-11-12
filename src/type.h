#include<iostream>
#include<sstream>
#include<fstream>
#include<string>
using namespace std;

void robotparser(ifstream &file,int num);
void locparser(ifstream &file,int num);
void connectionparser(ifstream &file,int num);
void Paramparser(stringstream &line);
void requestparser(ifstream &file, int num);
void eventparser(ifstream &file, int num);
enum LocType {
    JUNCTION, 
    BUILDING, 
    HOSPITAL, 
    DEPOT, 
    CHARGING, 
    COMMAND
 };

enum EventType 
{
    EV_BLOCK,
    EV_UNBLOCK, 
    EV_STATION_DOWN, 
    EV_STATION_UP,
    EV_SET_URGENCY, 
    EV_ROBOT_OFFLINE, 
    EV_ROBOT_ONLINE 
};
struct Event
{
    int time;
    EventType type;
    int arg1;                // connection / location / request / robot id, depending on type
    int arg2;                // new urgency for SET_URGENCY, otherwise -1

    Event()
    {
        time = 0;
        type = (EventType)EV_BLOCK;
        arg1 = -1;
        arg2 = -1;
    }
    Event(int t, EventType ty, int a1, int a2)
    {
        time = t;
        type = ty;
        arg1 = a1;
        arg2 = a2;
    }
};