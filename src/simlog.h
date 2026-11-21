#ifndef SIMLOG_H
#define SIMLOG_H

#include <iostream>
#include "sim_types.h"
using namespace std;


/*simlog.h it is a logging wrapper.
 Every line starts with [t=<step>]. Output goes to ONE stream:
 cout by default, or a file through setStream().
*/
class SimLog
{
    ostream* out;   // address of the stream we write to
    int step;       // current simulation time, printed on every line

public:
    SimLog()
    {
        out = &cout;
        step = 0;
    }

    void setStream(ostream& s) { out = &s; }
    void setStep(int t) { step = t; }
    void flush() { out->flush(); }

    //  environmental / operational events 
    void eventBlock(int connId, bool blocked)
    {
        *out << "[t=" << step << "] EVENT "
             << (blocked ? "BLOCK" : "UNBLOCK")
             << " conn=" << connId << "\n";
    }

    void eventStation(int locId, bool up)
    {
        *out << "[t=" << step << "] EVENT "
             << (up ? "STATION_UP" : "STATION_DOWN")
             << " loc=" << locId << "\n";
    }

    void eventUrgency(int reqId, int newUrgency)
    {
        *out << "[t=" << step << "] EVENT SET_URGENCY req=" << reqId
             << " urgency=" << newUrgency << "\n";
    }

    void eventRobotOnline(int robotId, bool online)
    {
        *out << "[t=" << step << "] EVENT "
             << (online ? "ROBOT_ONLINE" : "ROBOT_OFFLINE")
             << " robot=" << robotId << "\n";
    }

    // ---------------- request lifecycle ----------------
    void requestReported(int reqId, int locId, const char* catName, int urgency)
    {
        *out << "[t=" << step << "] REQUEST " << reqId << " REPORTED loc=" << locId
             << " cat=" << catName << " urgency=" << urgency << "\n";
    }

    void requestAssigned(int reqId, int robotId)
    {
        *out << "[t=" << step << "] REQUEST " << reqId
             << " PENDING -> ASSIGNED robot=" << robotId << "\n";
    }

    void requestInProgress(int reqId)
    {
        *out << "[t=" << step << "] REQUEST " << reqId
             << " ASSIGNED -> IN_PROGRESS\n";
    }

    void requestCompleted(int reqId)
    {
        *out << "[t=" << step << "] REQUEST " << reqId << " COMPLETED\n";
    }

    void requestFailed(int reqId, int reasonCode)
    {
        *out << "[t=" << step << "] REQUEST " << reqId
             << " FAILED reason=" << failReasonName(reasonCode) << "\n";
    }

    void requestReleased(int reqId, int robotId)
    {
        *out << "[t=" << step << "] REQUEST " << reqId
             << " ASSIGNED -> PENDING released_by_robot=" << robotId << "\n";
    }

    //  robot activity 
    void robotState(int robotId, int oldState, int newState)
    {
        *out << "[t=" << step << "] ROBOT " << robotId << " "
             << stateName(oldState) << " -> " << stateName(newState) << "\n";
    }

    void robotMove(int robotId, int fromLoc, int toLoc, int battery)
    {
        *out << "[t=" << step << "] ROBOT " << robotId << " MOVE "
             << fromLoc << " -> " << toLoc << " battery=" << battery << "\n";
    }

    void robotReroute(int robotId, int newCost)
    {
        *out << "[t=" << step << "] ROBOT " << robotId
             << " REROUTE new_cost=" << newCost << "\n";
    }

    void robotWait(int robotId, int locId)
    {
        *out << "[t=" << step << "] ROBOT " << robotId
             << " WAIT loc=" << locId << " no_route\n";
    }

    void robotRecharge(int robotId, int battery)
    {
        *out << "[t=" << step << "] ROBOT " << robotId
             << " RECHARGE battery=" << battery << "\n";
    }
};

#endif