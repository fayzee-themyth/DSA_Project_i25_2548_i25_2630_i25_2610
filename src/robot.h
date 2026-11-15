#ifndef ROBOT_H
#define ROBOT_H
#include <iostream>
#include <string>

using namespace std;
enum Capability {
    CAP_GENERAL, 
    CAP_MEDICAL,
    CAP_FIRE,    
    CAP_SUPPLY,  
    CAP_SEARCH   
};

enum Category {
    CAT_GENERAL, 
    CAT_MEDICAL, 
    CAT_FIRE,    
    CAT_SUPPLY,  
    CAT_SEARCH   
};
class Robot
{
    int id;
    int start_location;
    int current_location;
    int battery_level;
    int max_level;
    Category cat;
    Capability cap;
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
    Category getCat();
    Capability getCap();
    int getLocation();
    void moveTo(int); 
    int getMaxBattery();
    bool canServe(Category); 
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
