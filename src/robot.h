#ifndef ROBOT_H
#define ROBOT_H
#include <iostream>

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
    //current location
    bool Available;
    bool Travelling;
    bool Performing;
    bool Returning;
    bool Recharging;
    public:
    Robot(int id,int str_loc,int batt,int max, int cat_num,int cap_num, bool Aval, bool Trav, bool Perf, bool Ret, bool Rec);
    int getID();
    int getbatterlevel();
    Category getCat();
    Capability getCap();
    int getLocation();
    void moveTo(int); //read and update the current location
    int getMaxBattery();
    bool canServe(Category); //true if the robot is GENERAL or its capability matches the category
    bool isAvailable(); //and one function to set or change the 
    bool state (int); //that rejects illegal moves and keeps exactly one state active
    bool canAfford(int); //enough battery for this trip or task
    void drainBattery(int);
    void recharge(int); //adds up to max battery   
    //void assign(requestId) and 
    //release(), plus 
    //getAssignedRequest(): //which request it holds  
    void print(); //for the “display robot states” requirement
    

};


#endif
