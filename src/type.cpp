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
int lineNo = 0;
int paramMask = 0;

bool loadError(string msg)
{
    cerr << "Line " << lineNo << ": " << msg << endl;
    return false;
}

bool toInt(string s, int &out)
{
    if (s == "")
        return false;
    try
    {
        size_t pos = 0;
        out = stoi(s, &pos);
        if (pos != s.size())
            return false;
    }
    catch (...)
    {
        return false;
    }
    return true;
}

bool isHeader(string w)
{
    return w == "PARAM" || w == "LOCATIONS" || w == "CONNECTIONS" || w == "ROBOTS" || w == "REQUESTS" || w == "EVENTS" || w == "END";
}

bool shortSection(string section, int num, int found, string before)
{
    return loadError(section + " declares " + to_string(num) + " records but only " + to_string(found) + " found before " + before);
}

int toCapNum(string s)
{
    if (s == "GENERAL")
        return CAP_GENERAL;
    else if (s == "MEDICAL")
        return CAP_MEDICAL;
    else if (s == "FIRE")
        return CAP_FIRE;
    else if (s == "SUPPLY")
        return CAP_SUPPLY;
    else if (s == "SEARCH")
        return CAP_SEARCH;
    return -1;
}
int toLocType(string s)
{
    if (s == "JUNCTION")
        return JUNCTION;
    else if (s == "BUILDING")
        return BUILDING;
    else if (s == "HOSPITAL")
        return HOSPITAL;
    else if (s == "DEPOT")
        return DEPOT;
    else if (s == "CHARGING")
        return CHARGING;
    else if (s == "COMMAND")
        return COMMAND;
    return -1;
}
int toCatNum(string s)
{
    if (s == "MEDICAL")
        return CAT_MEDICAL;
    else if (s == "FIRE")
        return CAT_FIRE;
    else if (s == "SUPPLY")
        return CAT_SUPPLY;
    else if (s == "SEARCH")
        return CAT_SEARCH;
    return -1;
}

bool Paramparser(stringstream &ss)
{
    string type = "", val = "";
    ss >> type >> val;
    if (type == "" || val == "")
        return loadError("PARAM needs a key and a value");
    int v;
    if (!toInt(val, v) || v < 0)
        return loadError("PARAM " + type + " needs a non-negative number, found '" + val + "'");
    if (type == "max_steps")
    {
        if (v == 0)
            return loadError("max_steps must be more than 0");
        max_steps = v;
        paramMask |= 1;
    }
    else if (type == "speed")
    {
        if (v == 0)
            return loadError("speed must be more than 0");
        speed = v;
        paramMask |= 2;
    }
    else if (type == "battery_per_cost_unit")
    {
        battery_per_cost_unit = v;
        paramMask |= 4;
    }
    else if (type == "battery_per_work_step")
    {
        battery_per_work_step = v;
        paramMask |= 8;
    }
    else if (type == "recharge_per_step")
    {
        recharge_per_step = v;
        paramMask |= 16;
    }
    else
    {
        return loadError("unknown PARAM key '" + type + "'");
    }
    return true;
}

// id name type
bool locationparser(ifstream &file, int num)
{
    for (int i = 0; i < num; i++)
    {
        string line;
        if (!getline(file, line))
            return shortSection("LOCATIONS", num, i, "end of file");
        lineNo++;
        stringstream ss(line);
        string id, name, type;
        ss >> id;
        if (id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        if (isHeader(id))
            return shortSection("LOCATIONS", num, i, id);
        ss >> name >> type;
        if (ss.fail())
            return loadError("location needs: id name type");
        int idint;
        if (!toInt(id, idint))
            return loadError("location id '" + id + "' is not a number");
        if (idint != i + 1)
            return loadError("location id must be " + to_string(i + 1) + " (ids run 1..n in order), found " + id);
        int lt = toLocType(type);
        if (lt < 0)
            return loadError("unknown location type '" + type + "'");
        Location L1(idint, name, lt);
        locvec.push_back(L1);
    }
    return true;
}

// id location_a location_b cost status
bool connectionparser(ifstream &file, int num)
{
    for (int i = 0; i < num; i++)
    {
        string line;
        if (!getline(file, line))
            return shortSection("CONNECTIONS", num, i, "end of file");
        lineNo++;
        stringstream ss(line);
        string id, loc_a, loc_b, cost, status;
        ss >> id;
        if (id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        if (isHeader(id))
            return shortSection("CONNECTIONS", num, i, id);
        ss >> loc_a >> loc_b >> cost >> status;
        if (ss.fail())
            return loadError("connection needs: id location_a location_b cost status");
        int id1, a, b, c;
        if (!toInt(id, id1) || !toInt(loc_a, a) || !toInt(loc_b, b) || !toInt(cost, c))
            return loadError("connection has a field that is not a number");
        if (id1 != i + 1)
            return loadError("connection id must be " + to_string(i + 1) + " (ids run 1..n in order), found " + id);
        if (a < 1 || a > locvec.size() || b < 1 || b > locvec.size())
            return loadError("connection " + id + " refers to an unknown location");
        if (a == b)
            return loadError("connection " + id + " joins a location to itself");
        if (c <= 0)
            return loadError("connection " + id + " cost must be more than 0");
        if (status != "OPEN" && status != "BLOCKED")
            return loadError("connection status must be OPEN or BLOCKED, found '" + status + "'");
        bool stat = false;
        if (status == "BLOCKED")
            stat = true;
        Connection C1 = Connection(id1, a, b, c, stat);
        convec.push_back(C1);
    }
    return true;
}

// id start_location capability max_battery initial_battery
bool robotparser(ifstream &file, int num)
{
    for (int i = 0; i < num; i++)
    {
        string line;
        if (!getline(file, line))
            return shortSection("ROBOTS", num, i, "end of file");
        lineNo++;
        stringstream ss(line);
        string id, st_loc, cap, max_batt, initbat;
        ss >> id;
        if (id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        if (isHeader(id))
            return shortSection("ROBOTS", num, i, id);
        ss >> st_loc >> cap >> max_batt >> initbat;
        if (ss.fail())
            return loadError("robot needs: id start_location capability max_battery initial_battery");
        int idint, loc, mb, ib;
        if (!toInt(id, idint) || !toInt(st_loc, loc) || !toInt(max_batt, mb) || !toInt(initbat, ib))
            return loadError("robot has a field that is not a number");
        if (idint != i + 1)
            return loadError("robot id must be " + to_string(i + 1) + " (ids run 1..n in order), found " + id);
        if (loc < 1 || loc > locvec.size())
            return loadError("robot " + id + " starts at an unknown location " + st_loc);
        int capnum = toCapNum(cap);
        if (capnum < 0)
            return loadError("unknown robot capability '" + cap + "'");
        if (mb <= 0)
            return loadError("robot " + id + " max_battery must be more than 0");
        if (ib < 0 || ib > mb)
            return loadError("robot " + id + " initial_battery must be between 0 and max_battery");
        Robot R1 = Robot(idint, loc, ib, mb, capnum, capnum, true, false, false, false, false, false);
        robvec.push_back(R1);
    }
    return true;
}

// id report_time location category urgency duration_steps
bool requestparser(ifstream &file, int num)
{
    for (int i = 0; i < num; i++)
    {
        string line;
        if (!getline(file, line))
            return shortSection("REQUESTS", num, i, "end of file");
        lineNo++;
        stringstream ss(line);
        string id, time, loc, cat, urgency, duration;
        ss >> id;
        if (id == "" || id[0] == '#')
        {
            i--;
            continue;
        }
        if (isHeader(id))
            return shortSection("REQUESTS", num, i, id);
        ss >> time >> loc >> cat >> urgency >> duration;
        if (ss.fail())
            return loadError("request needs: id report_time location category urgency duration_steps");
        int idint, time1, loc1, urg1, dur1;
        if (!toInt(id, idint) || !toInt(time, time1) || !toInt(loc, loc1) || !toInt(urgency, urg1) || !toInt(duration, dur1))
            return loadError("request has a field that is not a number");
        if (idint != i + 1)
            return loadError("request id must be " + to_string(i + 1) + " (ids run 1..n in order), found " + id);
        if (time1 < 0)
            return loadError("request " + id + " report_time cannot be negative");
        if (loc1 < 1 || loc1 > locvec.size())
            return loadError("request " + id + " is at an unknown location " + loc);
        int catnum = toCatNum(cat);
        if (catnum < 0)
            return loadError("unknown request category '" + cat + "'");
        if (urg1 < 1 || urg1 > 5)
            return loadError("request " + id + " urgency must be 1 to 5");
        if (dur1 <= 0)
            return loadError("request " + id + " duration_steps must be more than 0");
        Request R1 = Request(idint, loc1, catnum, urg1, time1, dur1);
        reqvec.push_back(R1);
    }
    return true;
}

// time EVENTTYPE arg1 [arg2]     (arg2 only for SET_URGENCY)
bool eventparser(ifstream &file, int num)
{
    for (int i = 0; i < num; i++)
    {
        string line;
        if (!getline(file, line))
            return shortSection("EVENTS", num, i, "end of file");
        lineNo++;
        stringstream ss(line);
        string time, type, arg1, arg2;
        ss >> time;
        if (time == "" || time[0] == '#')
        {
            i--;
            continue;
        }
        if (isHeader(time))
            return shortSection("EVENTS", num, i, time);
        ss >> type >> arg1;
        if (ss.fail())
            return loadError("event needs: time TYPE id");
        int timeint, arg1int, arg2int = -1;
        if (!toInt(time, timeint) || timeint < 0)
            return loadError("event time '" + time + "' is not a valid number");
        if (!toInt(arg1, arg1int))
            return loadError("event target '" + arg1 + "' is not a number");
        int et;
        if (type == "BLOCK" || type == "UNBLOCK")
        {
            if (arg1int < 1 || arg1int > convec.size())
                return loadError("event refers to unknown connection " + arg1);
            if (type == "BLOCK")
                et = EV_BLOCK;
            else
                et = EV_UNBLOCK;
        }
        else if (type == "STATION_DOWN" || type == "STATION_UP")
        {
            if (arg1int < 1 || arg1int > locvec.size())
                return loadError("event refers to unknown location " + arg1);
            if (type == "STATION_DOWN")
                et = EV_STATION_DOWN;
            else
                et = EV_STATION_UP;
        }
        else if (type == "SET_URGENCY")
        {
            ss >> arg2;
            if (ss.fail() || !toInt(arg2, arg2int))
                return loadError("SET_URGENCY needs: time SET_URGENCY request_id new_urgency");
            if (arg1int < 1 || arg1int > reqvec.size())
                return loadError("event refers to unknown request " + arg1);
            if (arg2int < 1 || arg2int > 5)
                return loadError("SET_URGENCY new urgency must be 1 to 5");
            et = EV_SET_URGENCY;
        }
        else if (type == "ROBOT_OFFLINE" || type == "ROBOT_ONLINE")
        {
            if (arg1int < 1 || arg1int > robvec.size())
                return loadError("event refers to unknown robot " + arg1);
            if (type == "ROBOT_OFFLINE")
                et = EV_ROBOT_OFFLINE;
            else
                et = EV_ROBOT_ONLINE;
        }
        else
        {
            return loadError("unknown event type '" + type + "'");
        }
        Event E1 = Event(timeint, et, arg1int, arg2int);
        Eventvec.push_back(E1);
    }
    return true;
}