#include "request.h"

Request::Request()
{
    id = -1;
    location = -1;
    cat = CAT_GENERAL;
    urgency = 1;
    report_time = 0;
    duration = 0;
    state = REQ_PENDING;
    assigned_robot = -1;
}

Request::Request(int id, int loc, int cat_num, int urg, int rep_time, int dur)
{
    this->id = id;
    location = loc;
    cat = cat_num;
    urgency = urg;
    report_time = rep_time;
    duration = dur;
    state = REQ_PENDING;
    assigned_robot = -1;
}

int Request::getID()
{
    return id;
}
int Request::getLocation()
{
    return location;
}
int Request::getCat()
{
    return cat;
}
int Request::getUrgency()
{
    return urgency;
}
int Request::getReportTime()
{
    return report_time;
}
int Request::getDuration()
{
    return duration;
}
int Request::getState()
{
    return state;
}
int Request::getAssignedRobot()
{
    return assigned_robot;
}

void Request::setUrgency(int urg)
{
    urgency = urg;
}

// legal moves are following:
// Pending -> Assigned, Failed
// Assigned -> In-progress, Pending, Failed
// In-progress -> Completed, Pending, Failed
// Completed and Failed are final
bool Request::changeState(int newState)
{
    int ns = newState;
    bool ok = false;
    if (state == REQ_PENDING)
    {
        if (ns == REQ_ASSIGNED || ns == REQ_FAILED)
            ok = true;
    }
    else if (state == REQ_ASSIGNED)
    {
        if (ns == REQ_IN_PROGRESS || ns == REQ_PENDING || ns == REQ_FAILED)
            ok = true;
    }
    else if (state == REQ_IN_PROGRESS)
    {
        if (ns == REQ_COMPLETED || ns == REQ_PENDING || ns == REQ_FAILED)
            ok = true;
    }
    if (!ok)
        return false;
    state = ns;
    return true;
}

bool Request::assign(int robotId)
{
    if (state != REQ_PENDING)
        return false;
    assigned_robot = robotId;
    state = REQ_ASSIGNED;
    return true;
}

void Request::release()
{
    if (state != REQ_ASSIGNED && state != REQ_IN_PROGRESS)
        return;
    assigned_robot = -1;
    state = REQ_PENDING;
}