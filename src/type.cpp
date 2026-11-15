#include "type.h"
#include "robot.h"
#include "request.h"
#include "environment.h"
using namespace std;


extern DynArray<Location> locvec;
extern DynArray<Robot> robvec;
extern DynArray<Connection> convec;
extern DynArray<Event> Eventvec;
extern DynArray<Request> reqvec;
extern int max_steps = 0, speed = 0, battery_per_cost_unit = 0, battery_per_work_step = 0, recharge_per_step = 0;
int toCapNum(string s)
{
    if(s == "GENERAL") return CAP_GENERAL;
    else if(s == "MEDICAL") return CAP_MEDICAL;
    else if(s == "FIRE") return CAP_FIRE;
    else if(s == "SUPPLY") return CAP_SUPPLY;
    else if(s == "SEARCH") return CAP_SEARCH;
    return CAP_GENERAL;    
}
int toLocType(string s)
{
    if(s == "JUNCTION") 
    return JUNCTION;
    else if(s == "BUILDING") 
    return BUILDING;
    else if(s == "HOSPITAL") 
    return HOSPITAL;
    else if(s == "DEPOT") 
    return DEPOT;
    else if(s == "CHARGING") 
    return CHARGING;
    else if(s == "COMMAND") 
    return COMMAND;
    return JUNCTION;     
}
int toCatNum(string s)
{
    if(s == "MEDICAL") 
    return CAT_MEDICAL;
    else if(s == "FIRE")
    return CAT_FIRE;
    else if(s == "SUPPLY") 
    return CAT_SUPPLY;
    else if(s == "SEARCH") 
    return CAT_SEARCH;
    return CAT_GENERAL;     
}

bool Paramparser(stringstream &ss)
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
    else
    {
        cout<<"Unknown PARAM key was present in the file"<<endl;
        return false;
    }
    return true;
}

bool locationparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line))
         return false;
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
        int idint;
        try {
        idint = std::stoi(id);
        }
        catch (const std::invalid_argument& e) {
        std::cerr << "Invalid input: Not a valid number (" << e.what() << ")\n";
        return false;
        }
        catch (const std::out_of_range& e) {
        std::cerr << "Out of range: Number is too large for an int (" << e.what() << ")\n";
        return false;    
        }
        catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return false;
        }

        Location L1(idint,name,LocType(toLocType(type)));
        locvec.push_back(L1);
        return true;
    }
}


bool connectionparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line))
         return false;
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
            return false;;
        }
        ss >> loc_a >> loc_b >> cost >> status;
        int id1;
        try {
        id1 = std::stoi(id);
        }
        catch (const std::invalid_argument& e) {
        std::cerr << "Invalid input: Not a valid number (" << e.what() << ")\n";
        return false;
        }
        catch (const std::out_of_range& e) {
        std::cerr << "Out of range: Number is too large for an int (" << e.what() << ")\n";
        return false;    
        }
        catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return false;
        }

        bool stat=false;              
        if(status=="BLOCKED")
        stat=true;
        Connection C1= Connection(id1,stoi(loc_a),stoi(loc_b),stoi(cost),stat);
        convec.push_back(C1);
        return true;
    }
}


bool robotparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) 
        return false;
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
        int idint;
        try {
        idint = std::stoi(id);
        }
        catch (const std::invalid_argument& e) {
        std::cerr << "Invalid input: Not a valid number (" << e.what() << ")\n";
        return false;
        }
        catch (const std::out_of_range& e) {
        std::cerr << "Out of range: Number is too large for an int (" << e.what() << ")\n";
        return false;    
        }
        catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return false;
        }

        int capnum=toCapNum(cap);
        Robot R1= Robot(idint,stoi(st_loc),stoi(initbat),stoi(max_batt),capnum,capnum,true,false,false,false,false,false);
        robvec.push_back(R1);
        return true;

    }
}
bool requestparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) 
        return false;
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
        int idint,loc1,urg1,dur1,time1;
        try {
        idint = std::stoi(id);
        loc1 = std::stoi(loc);
        urg1 = std::stoi(urgency);
        dur1 = std::stoi(duration);
        time1 = std::stoi(duration);
        }
        catch (const std::invalid_argument& e) {
        std::cerr << "Invalid input: Not a valid number (" << e.what() << ")\n";
        return false;
        }
        catch (const std::out_of_range& e) {
        std::cerr << "Out of range: Number is too large for an int (" << e.what() << ")\n";
        return false;    
        }
        catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return false;
        }

       Request R1=Request(idint,loc1,toCatNum(cat),urg1,time1,dur1);
        reqvec.push_back(R1);
        return true;    
    }
}



bool eventparser(ifstream &file, int num)
{
    for(int i = 0; i < num; i++)
    {
        string line;
        if(!getline(file, line)) 
        return false;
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
        int idint;
        try {
            timeint = stoi(time);
            arg1int = stoi(arg1);
        }
        catch (const std::invalid_argument& e) {
        std::cerr << "Invalid input: Not a valid number (" << e.what() << ")\n";
        return false;
        }
        catch (const std::out_of_range& e) {
        std::cerr << "Out of range: Number is too large for an int (" << e.what() << ")\n";
        return false;    
        }
        catch (const std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
        return false;
        }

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
        return true;
    }
}