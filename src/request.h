#ifndef REQUEST_H
#define REQUEST_H
#include "robot.h"

enum RequestState {
    REQ_PENDING,
    REQ_ASSIGNED,
    REQ_IN_PROGRESS,
    REQ_COMPLETED,
    REQ_FAILED
};

class Request
{
    int id;
    int location;            
    Category cat;
    int urgency;             
    int report_time;
    int duration;            
    RequestState state;
    int assigned_robot;      
    public:
    Request();
    Request(int id, int loc, int cat_num, int urg, int rep_time, int dur);
    int getID();
    int getLocation();
    Category getCat();
    int getUrgency();
    int getReportTime();
    int getDuration();
    RequestState getState();
    int getAssignedRobot();
    void setUrgency(int urg);       
    bool changeState(int newState);  
    bool assign(int robotId);        
    void release();                  
};

#endif