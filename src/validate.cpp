#include "validate.h"
#include "environment.h"
#include <iostream>
using namespace std;

static void problem(int &bad, const char *section, int id, const char *msg)
{
    cout << "INVALID " << section << " id=" << id << ": " << msg << "\n";
    bad++;
}

bool validateScenario()
{
    int bad = 0;
    int L = locvec.size(), C = convec.size(), R = robvec.size(), Q = reqvec.size();

    if (max_steps <= 0)
    {
        cout << "INVALID PARAM max_steps must be > 0\n";
        bad++;
    }
    if (speed <= 0)
    {
        cout << "INVALID PARAM speed must be > 0\n";
        bad++;
    }
    if (battery_per_cost_unit < 0)
    {
        cout << "INVALID PARAM battery_per_cost_unit < 0\n";
        bad++;
    }
    if (battery_per_work_step < 0)
    {
        cout << "INVALID PARAM battery_per_work_step < 0\n";
        bad++;
    }
    if (recharge_per_step <= 0)
    {
        cout << "INVALID PARAM recharge_per_step must be > 0\n";
        bad++;
    }
    if (L == 0)
    {
        cout << "INVALID LOCATIONS: none loaded\n";
        bad++;
    }
    if (C == 0)
    {
        cout << "INVALID CONNECTIONS: none loaded\n";
        bad++;
    }
    if (R == 0)
    {
        cout << "INVALID ROBOTS: none loaded\n";
        bad++;
    }

    for (int i = 0; i < L; i++)
    {
        if (locvec[i].id != i + 1)
            problem(bad, "LOCATION", locvec[i].id, "ids must be 1..n in order");
        if (locvec[i].type < JUNCTION || locvec[i].type > COMMAND)
            problem(bad, "LOCATION", locvec[i].id, "unknown location type");
    }
    for (int i = 0; i < C; i++)
    {
        const Connection &c = convec[i];
        if (c.id != i + 1)
            problem(bad, "CONNECTION", c.id, "ids must be 1..n in order");
        if (c.a < 1 || c.a > L)
            problem(bad, "CONNECTION", c.id, "endpoint a does not exist");
        if (c.b < 1 || c.b > L)
            problem(bad, "CONNECTION", c.id, "endpoint b does not exist");
        if (c.a == c.b)
            problem(bad, "CONNECTION", c.id, "self loop");
        if (c.cost <= 0)
            problem(bad, "CONNECTION", c.id, "cost must be > 0");
    }
    for (int i = 0; i < R; i++)
    {
        Robot &r = robvec[i];
        if (r.getID() != i + 1)
            problem(bad, "ROBOT", r.getID(), "ids must be 1..n in order");
        if (r.getLocation() < 1 || r.getLocation() > L)
            problem(bad, "ROBOT", r.getID(), "start_location does not exist");
        if (r.getCap() < CAP_GENERAL || r.getCap() > CAP_SEARCH)
            problem(bad, "ROBOT", r.getID(), "unknown capability");
        if (r.getMaxBattery() <= 0)
            problem(bad, "ROBOT", r.getID(), "max_battery must be > 0");
        if (r.getbatterlevel() < 0 || r.getbatterlevel() > r.getMaxBattery())
            problem(bad, "ROBOT", r.getID(), "initial_battery out of range 0..max");
    }
    for (int i = 0; i < Q; i++)
    {
        Request &q = reqvec[i];
        if (q.getID() != i + 1)
            problem(bad, "REQUEST", q.getID(), "ids must be 1..n in order");
        if (q.getLocation() < 1 || q.getLocation() > L)
            problem(bad, "REQUEST", q.getID(), "location does not exist");
        if (q.getCat() < CAT_MEDICAL || q.getCat() > CAT_SEARCH)
            problem(bad, "REQUEST", q.getID(), "category must be MEDICAL/FIRE/SUPPLY/SEARCH");
        if (q.getUrgency() < 1 || q.getUrgency() > 5)
            problem(bad, "REQUEST", q.getID(), "urgency must be 1..5");
        if (q.getDuration() <= 0)
            problem(bad, "REQUEST", q.getID(), "duration_steps must be > 0");
        if (q.getReportTime() < 0 || q.getReportTime() > max_steps)
            problem(bad, "REQUEST", q.getID(), "report_time outside 0..max_steps");
    }
    for (int i = 0; i < Eventvec.size(); i++)
    {
        Event e = Eventvec[i];
        if (e.time < 0 || e.time > max_steps)
            problem(bad, "EVENT", i + 1, "time outside 0..max_steps");
        if (e.type == EV_BLOCK || e.type == EV_UNBLOCK)
        {
            if (e.arg1 < 1 || e.arg1 > C)
                problem(bad, "EVENT", i + 1, "connection id does not exist");
        }
        else if (e.type == EV_STATION_DOWN || e.type == EV_STATION_UP)
        {
            if (e.arg1 < 1 || e.arg1 > L)
                problem(bad, "EVENT", i + 1, "location id does not exist");
            else if (locvec[e.arg1 - 1].type != CHARGING)
                problem(bad, "EVENT", i + 1, "STATION event on a non-CHARGING location");
        }
        else if (e.type == EV_SET_URGENCY)
        {
            if (e.arg1 < 1 || e.arg1 > Q)
                problem(bad, "EVENT", i + 1, "request id does not exist");
            if (e.arg2 < 1 || e.arg2 > 5)
                problem(bad, "EVENT", i + 1, "new urgency must be 1..5");
        }
        else if (e.type == EV_ROBOT_OFFLINE || e.type == EV_ROBOT_ONLINE)
        {
            if (e.arg1 < 1 || e.arg1 > R)
                problem(bad, "EVENT", i + 1, "robot id does not exist");
        }
        else
            problem(bad, "EVENT", i + 1, "unknown event type");
    }

    if (bad == 0)
        cout << "validation: OK (" << L << " locations, " << C << " connections, "
             << R << " robots, " << Q << " requests, " << Eventvec.size() << " events)\n";
    else
        cout << "validation: " << bad << " problem(s) found\n";
    return bad == 0;
}