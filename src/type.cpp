#include "type.h"
using namespace std;

// simulation params (if you declare these in type.h, make them extern there and remove this line)
int max_steps = 0, speed = 0, battery_per_cost_unit = 0, battery_per_work_step = 0, recharge_per_step = 0;

// ss = rest of the PARAM line, i.e. "key value" (caller already consumed the word PARAM)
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

// id name type
void locationparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) return;          // file ended before num records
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
        // store: stoi(id), name, type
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
        // store: stoi(id), stoi(loc_a), stoi(loc_b), stoi(cost), status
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
        // store: stoi(id), stoi(st_loc), cap, stoi(max_batt), stoi(initbat)
    }
}

// id report_time location category urgency duration_steps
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
        ss >> time;
        if(time == "" || time[0] == '#')
        {
            i--;
            continue;
        }
        ss >> type >> arg1;
        if(type == "BLOCK" || type == "UNBLOCK")                 // arg1 = connection id
        {
            // store: stoi(time), type, stoi(arg1)
        }
        else if(type == "STATION_DOWN" || type == "STATION_UP")  // arg1 = location id
        {
            // store: stoi(time), type, stoi(arg1)
        }
        else if(type == "SET_URGENCY")                           // arg1 = request id, arg2 = new urgency
        {
            ss >> arg2;
            // store: stoi(time), type, stoi(arg1), stoi(arg2)
        }
        else if(type == "ROBOT_OFFLINE" || type == "ROBOT_ONLINE") // arg1 = robot id
        {
            // store: stoi(time), type, stoi(arg1)
        }
    }
}