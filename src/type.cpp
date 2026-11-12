#include "type.h"
#include "robot.h"
#include "request.h"
#include "environment.h"
using namespace std;


DynArray<Location> locvec;
DynArray<Robot> robvec;
DynArray<Connection> convec;
DynArray<Event> Eventvec;
DynArray<Request> reqvec;
int max_steps = 0, speed = 0, battery_per_cost_unit = 0, battery_per_work_step = 0, recharge_per_step = 0;
int toCapNum(string s)
{
    if(s == "GENERAL") return CAP_GENERAL;
    else if(s == "MEDICAL") return CAP_MEDICAL;
    else if(s == "FIRE") return CAP_FIRE;
    else if(s == "SUPPLY") return CAP_SUPPLY;
    else if(s == "SEARCH") return CAP_SEARCH;
    return CAP_GENERAL;     // unknown word: error line goes here later
}
int toLocType(string s)
{
    if(s == "JUNCTION") return JUNCTION;
    else if(s == "BUILDING") return BUILDING;
    else if(s == "HOSPITAL") return HOSPITAL;
    else if(s == "DEPOT") return DEPOT;
    else if(s == "CHARGING") return CHARGING;
    else if(s == "COMMAND") return COMMAND;
    return JUNCTION;     // unknown word: this is where your error line goes later
}

void Paramparser(stringstream &ss)
{
    string type = "", val = "";
    ss >> type >> val;
    if(type == "max_steps")
    {
        max_steps = stoi(val);
    }
    else if(type == "speed")
    {
        speed = stoi(val);
    }
    else if(type == "battery_per_cost_unit")
    {
        battery_per_cost_unit = stoi(val);
    }
    else if(type == "battery_per_work_step")
    {
        battery_per_work_step = stoi(val);
    }
    else if(type == "recharge_per_step")
    {
        recharge_per_step = stoi(val);
    }
    return;
}

void locationparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) return;
        stringstream ss(line);
        string id, name, type;
        ss >> id;
        if(id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        else if(stoi(id) != i + 1)
        {
            return;
        }
        ss >> name >> type;
        int idint=stoi(id);
        Location L1(idint,name,LocType(toLocType(type)));
        locvec.push_back(L1);
    }
}

// id location_a location_b cost status
void connectionparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) return;
        stringstream ss(line);
        string id, loc_a, loc_b, cost, status;
        ss >> id;
        if(id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        else if(stoi(id) != i + 1)
        {
            return;
        }
        ss >> loc_a >> loc_b >> cost >> status;
        int id1=stoi(id);
        bool stat=false;                 // Connection's last parameter is "blocked"
        if(status=="BLOCKED")
        stat=true;
        Connection C1= Connection(id1,stoi(loc_a),stoi(loc_b),stoi(cost),stat);
        convec.push_back(C1);
    }
}


// id start_location capability max_battery initial_battery
void robotparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) return;
        stringstream ss(line);
        string id, st_loc, cap, max_batt, initbat;
        ss >> id;
        if(id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        else if(stoi(id) != i + 1)
        {
            return;
        }
        ss >> st_loc >> cap >> max_batt >> initbat;
        int idint=stoi(id);
        int capnum=toCapNum(cap);
        Robot R1= Robot(idint,stoi(st_loc),stoi(initbat),stoi(max_batt),capnum,capnum,true,false,false,false,false);
        robvec.push_back(R1);
        // st_loc is read but not stored: Robot has no location field yet
    }
}// id report_time location category urgency duration_steps
void requestparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) return;
        stringstream ss(line);
        string id, time, loc, cat, urgency, duration;
        ss >> id;
        if(id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        else if(stoi(id) != i + 1)
        {
            return;
        }
        ss >> time >> loc >> cat >> urgency >> duration;
        // store: stoi(id), stoi(time), stoi(loc), cat, stoi(urgency), stoi(duration)
        // (waiting for the Request class)
        Request R1=Request(stoi(id),stoi(loc),stoi(cat),stoi(urgency),stoi(time),stoi(duration));
    }
}

// time EVENTTYPE arg1 [arg2]     (arg2 only for SET_URGENCY)
void eventparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) return;
        stringstream ss(line);
        string time, type, arg1, arg2;
        int timeint, arg1int, arg2int = -1;
        int et = EV_BLOCK;
        ss >> time;
        if(time == "" || time[0] == '#')
        {
            i--;
            continue;
        }
        ss >> type >> arg1;
        timeint = stoi(time);
        arg1int = stoi(arg1);
        if(type == "BLOCK" || type == "UNBLOCK")                 // arg1 = connection id
        {
            if(type == "BLOCK") et = EV_BLOCK;
            else et = 1;
        }
        else if(type == "STATION_DOWN" || type == "STATION_UP")  // arg1 = location id
        {
            if(type == "STATION_DOWN") et = EV_STATION_DOWN;
            else et = EV_STATION_UP;
        }
        else if(type == "SET_URGENCY")                           // arg1 = request id, arg2 = new urgency
        {
            ss >> arg2;
            arg2int = stoi(arg2);
            et = EV_SET_URGENCY;
        }
        else if(type == "ROBOT_OFFLINE" || type == "ROBOT_ONLINE") // arg1 = robot id
        {
            if(type == "ROBOT_OFFLINE")
             et = EV_ROBOT_OFFLINE;
            else et = EV_ROBOT_ONLINE;
        }
        Event E1= Event(timeint,(EventType)et,arg1int,arg2int);
        Eventvec.push_back(E1);
    }
}