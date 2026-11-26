#ifndef REQUEST_H
#define REQUEST_H
#include "robot.h"

const int REQ_PENDING     = 0;
const int REQ_ASSIGNED    = 1;
const int REQ_IN_PROGRESS = 2;
const int REQ_COMPLETED   = 3;
const int REQ_FAILED      = 4;

class Request
{
    int id;
    int location;            
    int cat;
    int urgency;             
    int report_time;
    int duration;            
    int state;
    int assigned_robot;      
    public:
    Request();
    Request(int id, int loc, int cat_num, int urg, int rep_time, int dur);
    int getID();
    int getLocation();
    int getCat();
    int getUrgency();
    int getReportTime();
    int getDuration();
    int getState();
    int getAssignedRobot();
    void setUrgency(int urg);       
    bool changeState(int newState);  
    bool assign(int robotId);        
    void release();                  
};

#endif