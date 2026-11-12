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
    int location;            // id of the Location struct
    Category cat;
    int urgency;             // 1 (low) to 5 (critical)
    int report_time;
    int duration;            // work steps needed
    RequestState state;
    int assigned_robot;      // robot id, -1 when none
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
    void setUrgency(int urg);        // for the SET_URGENCY event
    bool changeState(int newState);  // rejects illegal moves
    bool assign(int robotId);        // refuses anything that is not Pending
    void release();                  // back to Pending, robot cleared
};

#endif