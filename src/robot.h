#ifndef ROBOT_H
#define ROBOT_H
#include <iostream>
#include <string>

using namespace std;
const int CAP_GENERAL = 0;
const int CAP_MEDICAL = 1;
const int CAP_FIRE    = 2;
const int CAP_SUPPLY  = 3;
const int CAP_SEARCH  = 4;

const int CAT_GENERAL = 0;
const int CAT_MEDICAL = 1;
const int CAT_FIRE    = 2;
const int CAT_SUPPLY  = 3;
const int CAT_SEARCH  = 4;
class Robot
{
    int id;
    int start_location;
    int current_location;
    int battery_level;
    int max_level;
    int cat;
    int cap;
    bool Available;
    bool Travelling;
    bool Performing;
    bool Returning;
    bool Recharging;
    bool unavailable;
    public:
    Robot();
    Robot(int id,int str_loc,int batt,int max, int cat_num,int cap_num, bool Aval, bool Trav, bool Perf, bool Ret, bool Rec,bool unv);
    int getID();
    int getbatterlevel();
    int getCat();
    int getCap();
    int getLocation();
    void moveTo(int); 
    int getMaxBattery();
    bool canServe(int); 
    bool isAvailable();  
    bool state (int); 
    bool canAfford(int); 
    void drainBattery(int);
    void recharge(int); 
    //void assign(requestId) and 
    //release(), plus 
    //getAssignedRequest():   
    void print(); 
};


#endif
