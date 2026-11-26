#include "simulation.h"
#include "environment.h"

static const char *catName(int c)
{
    if (c == CAT_MEDICAL)
        return "MEDICAL";
    if (c == CAT_FIRE)
        return "FIRE";
    if (c == CAT_SUPPLY)
        return "SUPPLY";
    if (c == CAT_SEARCH)
        return "SEARCH";
    return "GENERAL";
}

// Is the road between two neighbouring locations currently blocked?
static bool edgeBlocked(int a, int b)
{
    if (a < 1 || a > locvec.size())
        return true;
    const Location &L = locvec[a - 1];
    for (int k = 0; k < L.edges.size(); k++)
    {
        int ci = L.edges[k] - 1;
        if (ci < 0 || ci >= convec.size())
            continue;
        const Connection &c = convec[ci];
        if ((c.a == a && c.b == b) || (c.a == b && c.b == a))
            return c.blocked;
    }
    return true;
}

Simulation::Simulation()
{
    time = 0;
    eventCursor = 0;
    lastUnblockTime = -1;
    env = 0;
}

Simulation::~Simulation()
{
    for (int i = 0; i < routes.size(); i++)
        delete routes[i];
}

bool Simulation::init(Environment *e)
{
    env = e;
    if (env == 0)
        return false;
    if (locvec.size() == 0 || robvec.size() == 0)
        return false;

    env->build();
    sortEventsByTime(Eventvec);
    lastUnblockTime = computeLastUnblockTime(Eventvec);

    time = 0;
    eventCursor = 0;

    for (int i = 0; i < robvec.size(); i++)
    {
        motion.push_back(Motion());
        routes.push_back(new Queue<int>(locvec.size() + 1));
        offline.push_back(false);
        wantCharge.push_back(false);
        counters.busySteps.push_back(0);
        motion[i].lastLocLeft = robvec[i].getLocation();
    }
    for (int i = 0; i < reqvec.size(); i++)
        failReason.push_back(FR_NONE);

    return true;
}

void Simulation::setStream(ostream &s) { log.setStream(s); }
int Simulation::getTime() { return time; }
Counters &Simulation::getCounters() { return counters; }

// Authoritative state change + accurate log line.
void Simulation::setState(int ri, int newState)
{
    int old = motion[ri].state;
    if (old == newState)
        return;
    motion[ri].state = newState;
    if (newState >= RS_AVAILABLE && newState <= RS_RECHARGING)
        robvec[ri].state(newState); // best-effort sync with the model
    log.robotState(robvec[ri].getID(), old, newState);
}

//  phase 1: events 
void Simulation::applyEvents()
{
    while (eventCursor < Eventvec.size() && Eventvec[eventCursor].time <= time)
    {
        Event e = Eventvec[eventCursor];

        if (e.type == EV_BLOCK)
        {
            env->setBlocked(e.arg1, true);
            log.eventBlock(e.arg1, true);
        }
        else if (e.type == EV_UNBLOCK)
        {
            env->setBlocked(e.arg1, false);
            log.eventBlock(e.arg1, false);
        }
        else if (e.type == EV_STATION_DOWN)
        {
            env->setStationUp(e.arg1, false);
            log.eventStation(e.arg1, false);
        }
        else if (e.type == EV_STATION_UP)
        {
            env->setStationUp(e.arg1, true);
            log.eventStation(e.arg1, true);
        }
        else if (e.type == EV_SET_URGENCY)
        {
            if (e.arg1 >= 1 && e.arg1 <= reqvec.size())
            {
                reqvec[e.arg1 - 1].setUrgency(e.arg2);
                pending.onUrgencyChanged(e.arg1, e.arg2);
            }
            log.eventUrgency(e.arg1, e.arg2);
        }
        else if (e.type == EV_ROBOT_OFFLINE)
        {
            log.eventRobotOnline(e.arg1, false);
            int ri = e.arg1 - 1;
            if (ri >= 0 && ri < robvec.size())
            {
                if (motion[ri].nextLoc != -1) // snap back mid-edge
                {
                    robvec[ri].moveTo(motion[ri].lastLocLeft);
                    motion[ri].nextLoc = -1;
                    motion[ri].edgeRemaining = 0;
                }
                int tmp;
                while (routes[ri]->dequeue(tmp))
                {
                }
                if (motion[ri].assignedRequest != -1)
                    releaseRequest(motion[ri].assignedRequest, e.arg1);
                motion[ri].targetCharger = -1;
                offline[ri] = true;
                setState(ri, RS_UNAVAILABLE);
            }
        }
        else if (e.type == EV_ROBOT_ONLINE)
        {
            log.eventRobotOnline(e.arg1, true);
            int ri = e.arg1 - 1;
            if (ri >= 0 && ri < robvec.size())
            {
                offline[ri] = false;
                setState(ri, RS_AVAILABLE);
            }
        }
        eventCursor++;
    }
}

//  phase 2: new requests
void Simulation::admitRequests()
{
    for (int i = 0; i < reqvec.size(); i++)
    {
        Request &r = reqvec[i];
        if (r.getReportTime() != time)
            continue;

        log.requestReported(r.getID(), r.getLocation(), catName(r.getCat()), r.getUrgency());

        bool capable = false;
        for (int j = 0; j < robvec.size(); j++)
            if (capabilityMatches(robvec[j].getCap(), r.getCat()))
            {
                capable = true;
                break;
            }
        if (!capable)
        {
            markFailed(i, FR_NO_CAPABLE_ROBOT);
            continue;
        }

        //  best case - every road open, full battery, any charger
        env->distancesFrom(r.getLocation(), dist, prev, true);
        int bestCharger = env->nearestChargerCost(dist, false);
        bool feasible = false;
        for (int j = 0; j < robvec.size(); j++)
        {
            if (!capabilityMatches(robvec[j].getCap(), r.getCat()))
                continue;
            int rl = robvec[j].getLocation();
            if (rl < 1 || rl >= dist.size() || dist[rl] >= INF)
                continue;
            if (canAffordMission(robvec[j].getMaxBattery(), dist[rl], bestCharger,
                                 r.getDuration(), battery_per_cost_unit, battery_per_work_step))
            {
                feasible = true;
                break;
            }
        }
        if (!feasible)
        {
            markFailed(i, FR_ENERGY_INFEASIBLE);
            continue;
        }

        pending.push(r.getID(), r.getUrgency(), r.getReportTime());
    }
}

//  phase 3: assignment 
void Simulation::assignRequests()
{
    bool anyAvailable = false;
    for (int i = 0; i < robvec.size(); i++)
        if (!offline[i] && motion[i].state == RS_AVAILABLE)
        {
            anyAvailable = true;
            break;
        }
    if (!anyAvailable)
        return;

    PendingKey k;
    while (pending.pop(k))
    {
        int ri = k.id - 1;
        if (ri < 0 || ri >= reqvec.size())
            continue;
        Request &r = reqvec[ri];
        if (r.getState() != REQ_PENDING)
            continue;

        env->distancesFrom(r.getLocation(), dist, prev);
        int chargerCost = env->nearestChargerCost(dist, true);

        int bestId = -1, bestCost = 0, eligible = 0;
        for (int j = 0; j < robvec.size(); j++)
        {
            if (offline[j] || motion[j].state != RS_AVAILABLE)
                continue;
            if (!capabilityMatches(robvec[j].getCap(), r.getCat()))
                continue;
            int rl = robvec[j].getLocation();
            if (rl < 1 || rl >= dist.size() || dist[rl] >= INF)
                continue;
            if (!canAffordMission(robvec[j].getbatterlevel(), dist[rl], chargerCost,
                                  r.getDuration(), battery_per_cost_unit, battery_per_work_step))
            {
                wantCharge[j] = true;
                continue;
            } // stranded by reserve so go charge
            eligible++;
            if (betterCandidate(dist[rl], robvec[j].getID(), bestCost, bestId))
            {
                bestId = robvec[j].getID();
                bestCost = dist[rl];
            }
        }
        if (eligible >= 2)
            counters.conflicts++;

        if (bestId == -1)
        {
            bool anyReach = false;
            for (int j = 0; j < robvec.size(); j++)
            {
                if (!capabilityMatches(robvec[j].getCap(), r.getCat()))
                    continue;
                int rl = robvec[j].getLocation();
                if (rl >= 1 && rl < dist.size() && dist[rl] < INF)
                {
                    anyReach = true;
                    break;
                }
            }
            if (unreachablePermanent(anyReach, time, lastUnblockTime))
            {
                markFailed(ri, FR_UNREACHABLE);
                continue;
            }
            pending.defer(k);
            continue;
        }

        int bj = bestId - 1;
        env->pathTo(robvec[bj].getLocation(), prev, path);

        r.assign(bestId);
        log.requestAssigned(r.getID(), bestId);
        setState(bj, RS_TRAVELLING);

        motion[bj].assignedRequest = r.getID();
        motion[bj].workRemaining = 0;
        motion[bj].nextLoc = -1;
        motion[bj].edgeRemaining = 0;
        motion[bj].lastLocLeft = robvec[bj].getLocation();
        wantCharge[bj] = false;

        int tmp;
        while (routes[bj]->dequeue(tmp))
        {
        }
        for (int i = 1; i < path.size(); i++)
            routes[bj]->enqueue(path[i]);

        int wait = time - r.getReportTime();
        counters.sumAssignTime += wait;
        if (wait > counters.maxAssignTime)
            counters.maxAssignTime = wait;
    }
    pending.requeueDeferred();
}

// Rebuild a route toward targetLoc. Search is rooted at the TARGET so that
// following prev from the robot already gives travel order.
bool Simulation::rebuildRoute(int ri, int targetLoc, bool logAsReroute)
{
    env->distancesFrom(targetLoc, dist, prev);
    int cur = robvec[ri].getLocation();
    if (cur < 1 || cur >= dist.size() || dist[cur] >= INF)
        return false;
    env->pathTo(cur, prev, path);
    int tmp;
    while (routes[ri]->dequeue(tmp))
    {
    }
    for (int p = 1; p < path.size(); p++)
        routes[ri]->enqueue(path[p]);
    if (logAsReroute)
        log.robotReroute(robvec[ri].getID(), dist[cur]);
    return true;
}

//  phase 4: movement
void Simulation::moveRobots()
{
    for (int i = 0; i < robvec.size(); i++)
    {
        if (offline[i])
            continue;
        Motion &m = motion[i];

        bool toRequest = (m.assignedRequest != -1 && m.workRemaining == 0);
        bool toCharger = (m.targetCharger != -1 &&
                          robvec[i].getLocation() != m.targetCharger);
        if (!toRequest && !toCharger)
            continue;

        int target = toRequest ? reqvec[m.assignedRequest - 1].getLocation() : m.targetCharger;


        if (m.nextLoc == -1 && routes[i]->isEmpty() && robvec[i].getLocation() != target)
        {
            if (!rebuildRoute(i, target))
            {
                log.robotWait(robvec[i].getID(), robvec[i].getLocation());
                if (toRequest)
                    releaseRequest(m.assignedRequest, robvec[i].getID());
                else
                {
                    m.targetCharger = -1;
                    setState(i, RS_AVAILABLE);
                }
                continue;
            }
        }

        int credits = speed;
        while (credits > 0)
        {
            if (m.nextLoc == -1)
            {
                int next;
                if (!routes[i]->dequeue(next))
                    break;
                int cur = robvec[i].getLocation();

                if (edgeBlocked(cur, next)) // finish-the-edge rule already honoured
                {
                    if (!rebuildRoute(i, target))
                    {
                        log.robotWait(robvec[i].getID(), cur);
                        if (m.assignedRequest != -1)
                            releaseRequest(m.assignedRequest, robvec[i].getID());
                        else
                        {
                            m.targetCharger = -1;
                            setState(i, RS_AVAILABLE);
                        }
                        break;
                    }
                    if (!routes[i]->dequeue(next))
                        break;
                    cur = robvec[i].getLocation();
                }

                m.lastLocLeft = cur;
                m.nextLoc = next;
                m.edgeRemaining = env->edgeCost(cur, next);
                if (m.edgeRemaining <= 0)
                {
                    m.nextLoc = -1;
                    break;
                }
            }

            int use = (credits < m.edgeRemaining) ? credits : m.edgeRemaining;
            m.edgeRemaining -= use;
            credits -= use;

            int drain = use * battery_per_cost_unit;
            robvec[i].drainBattery(drain);
            counters.batteryConsumed += drain;
            counters.totalDistance += use;

            if (m.edgeRemaining == 0)
            {
                int from = m.lastLocLeft;
                robvec[i].moveTo(m.nextLoc);
                m.nextLoc = -1;
                log.robotMove(robvec[i].getID(), from, robvec[i].getLocation(),
                              robvec[i].getbatterlevel());

                if (robvec[i].getbatterlevel() == 0)
                {
                    int at = robvec[i].getLocation();
                    bool canChargeHere = (at >= 1 && at <= locvec.size()
                                          && locvec[at - 1].type == CHARGING
                                          && locvec[at - 1].stationUp);
                    int tmp;
                    while (routes[i]->dequeue(tmp))
                    {
                    }
                    if (m.assignedRequest != -1)
                        releaseRequest(m.assignedRequest, robvec[i].getID());
                    m.targetCharger = -1;
                    if (canChargeHere)
                    {
                        m.targetCharger = at;
                        setState(i, RS_RECHARGING);
                    }
                    else
                    {
                        offline[i] = true;
                        setState(i, RS_UNAVAILABLE);
                    }
                    break;
                }
            }
        }
    }
}

//  phase 5: work, completion, charging 
void Simulation::workAndRecharge()
{
    for (int i = 0; i < robvec.size(); i++)
    {
        if (offline[i])
            continue;
        Motion &m = motion[i];
        int id = robvec[i].getID();

        // arrive at request then start work
        if (m.assignedRequest != -1 && m.workRemaining == 0 && m.nextLoc == -1)
        {
            Request &r = reqvec[m.assignedRequest - 1];
            if (robvec[i].getLocation() == r.getLocation() && routes[i]->isEmpty())
            {
                if (r.getState() == REQ_ASSIGNED)
                {
                    r.changeState(REQ_IN_PROGRESS);
                    log.requestInProgress(r.getID());
                    setState(i, RS_PERFORMING);
                }
                m.workRemaining = r.getDuration();
                if (m.workRemaining == 0)
                    m.workRemaining = 1;
            }
        }

        // working
        if (m.assignedRequest != -1 && m.workRemaining > 0)
        {
            robvec[i].drainBattery(battery_per_work_step);
            counters.batteryConsumed += battery_per_work_step;
            m.workRemaining--;

            if (m.workRemaining == 0)
            {
                Request &r = reqvec[m.assignedRequest - 1];
                r.changeState(REQ_COMPLETED);
                log.requestCompleted(r.getID());
                counters.completed++;
                int resp = time - r.getReportTime();
                counters.sumResponseTime += resp;
                if (resp > counters.maxResponseTime)
                    counters.maxResponseTime = resp;
                m.assignedRequest = -1;

                if (needsRecharge(robvec[i].getbatterlevel(), robvec[i].getMaxBattery()))
                    sendToCharger(i);
                else
                    setState(i, RS_AVAILABLE);
            }
            continue;
        }

        // charging
        if (m.targetCharger != -1 && robvec[i].getLocation() == m.targetCharger)
        {
            if (!locvec[m.targetCharger - 1].stationUp)
            {
                m.targetCharger = -1;
                setState(i, RS_AVAILABLE);
                if (needsRecharge(robvec[i].getbatterlevel(), robvec[i].getMaxBattery()))
                    sendToCharger(i);
                continue;
            }
            setState(i, RS_RECHARGING);
            if (robvec[i].getbatterlevel() < robvec[i].getMaxBattery())
            {
                int before = robvec[i].getbatterlevel();
                robvec[i].recharge(recharge_per_step);
                counters.batteryRecharged += robvec[i].getbatterlevel() - before;
                log.robotRecharge(id, robvec[i].getbatterlevel());
            }
            if (robvec[i].getbatterlevel() >= robvec[i].getMaxBattery())
            {
                m.targetCharger = -1;
                setState(i, RS_AVAILABLE);
            }
            continue;
        }

        // idle top-up: below 20%, or stranded by the reserve rule
        if (m.assignedRequest == -1 && m.targetCharger == -1 && m.state == RS_AVAILABLE)
        {
            if (needsRecharge(robvec[i].getbatterlevel(), robvec[i].getMaxBattery()) || wantCharge[i])
            {
                wantCharge[i] = false;
                if (robvec[i].getbatterlevel() < robvec[i].getMaxBattery())
                    sendToCharger(i);
            }
        }
    }
}

// Nearest working charger--- the route search must be rooted at the
// CHARGER, not at the robot, so that prev leads the robot toward it.
void Simulation::sendToCharger(int ri)
{
    int here = robvec[ri].getLocation();
    env->distancesFrom(here, dist, prev);

    int best = -1, bestCost = INF;
    for (int i = 0; i < locvec.size(); i++)
    {
        const Location &L = locvec[i];
        if (L.type != CHARGING || !L.stationUp)
            continue;
        if (L.id >= dist.size() || dist[L.id] >= INF)
            continue;
        if (dist[L.id] < bestCost)
        {
            bestCost = dist[L.id];
            best = L.id;
        }
    }

    if (best == -1)
    {
        setState(ri, RS_AVAILABLE);
        return;
    }

    motion[ri].targetCharger = best;
    if (here == best)
    {
        setState(ri, RS_RECHARGING);
        return;
    }

    setState(ri, RS_RETURNING);
    rebuildRoute(ri, best, false);
}

//  shared helpers 
void Simulation::releaseRequest(int reqId, int robotId)
{
    int ri = reqId - 1, bj = robotId - 1;
    if (ri < 0 || ri >= reqvec.size() || bj < 0 || bj >= robvec.size())
        return;

    reqvec[ri].release();
    log.requestReleased(reqId, robotId);
    counters.reassignments++;

    motion[bj].assignedRequest = -1;
    motion[bj].workRemaining = 0;
    motion[bj].nextLoc = -1;
    motion[bj].edgeRemaining = 0;
    int tmp;
    while (routes[bj]->dequeue(tmp))
    {
    }
    setState(bj, RS_AVAILABLE);

    pending.push(reqId, reqvec[ri].getUrgency(), reqvec[ri].getReportTime());
}

void Simulation::markFailed(int reqIndex, int reason)
{
    failReason[reqIndex] = reason;
    reqvec[reqIndex].changeState(REQ_FAILED);
    log.requestFailed(reqvec[reqIndex].getID(), reason);
    if (reason == FR_NO_CAPABLE_ROBOT)
        counters.failedF1++;
    else if (reason == FR_ENERGY_INFEASIBLE)
        counters.failedF2++;
    else
        counters.failedF3++;
    pending.remove(reqvec[reqIndex].getID());
}

//  driving 
void Simulation::step()
{
    log.setStep(time);
    applyEvents();
    admitRequests();
    assignRequests();
    moveRobots();
    workAndRecharge();

    for (int i = 0; i < robvec.size(); i++)
        if (motion[i].assignedRequest != -1 || motion[i].targetCharger != -1)
            counters.busySteps[i]++;

    time++;
}

bool Simulation::isFinished()
{
    if (time >= max_steps)
        return true;
    for (int i = 0; i < reqvec.size(); i++)
    {
        if (requestIsOpen(reqvec[i].getState()))
            return false;
        if (reqvec[i].getReportTime() > time)
            return false;
    }
    if (eventCursor < Eventvec.size())
        return false;
    return true;
}

void Simulation::runAll()
{
    while (!isFinished())
        step();
    log.flush();
}

//  reporting 
void Simulation::printSummary()
{
    int remaining = 0;
    for (int i = 0; i < reqvec.size(); i++)
        if (requestIsOpen(reqvec[i].getState()))
            remaining++;

    cout << "\n===== FINAL STATISTICS =====\n";
    cout << "steps run          : " << time << "\n";
    cout << "requests completed : " << counters.completed << "\n";
    cout << "failed F1/F2/F3    : " << counters.failedF1 << " / "
         << counters.failedF2 << " / " << counters.failedF3 << "\n";
    cout << "remaining          : " << remaining << "\n";
    cout << "conflicts          : " << counters.conflicts << "\n";
    cout << "reassignments      : " << counters.reassignments << "\n";
    cout << "total distance     : " << counters.totalDistance << "\n";
    cout << "battery consumed   : " << counters.batteryConsumed << "\n";
    cout << "battery recharged  : " << counters.batteryRecharged << "\n";
    if (counters.completed > 0)
        cout << "avg response time  : "
             << (double)counters.sumResponseTime / counters.completed << "\n";
    cout << "max response time  : " << counters.maxResponseTime << "\n";
    cout << "max time to assign : " << counters.maxAssignTime << "\n";
    cout << "robot utilization  :\n";
    double sum = 0.0;
    for (int i = 0; i < robvec.size(); i++)
    {
        double u = (time > 0) ? (double)counters.busySteps[i] / time : 0.0;
        sum += u;
        cout << "  robot " << robvec[i].getID() << " busy "
             << counters.busySteps[i] << "/" << time << " = " << u << "\n";
    }
    if (robvec.size() > 0)
        cout << "avg utilization    : " << sum / robvec.size() << "\n";
}

void Simulation::printRobots()
{
    cout << "\n--- ROBOTS at t=" << time << " ---\n";
    for (int i = 0; i < robvec.size(); i++)
        cout << "robot " << robvec[i].getID()
             << " loc=" << robvec[i].getLocation()
             << " battery=" << robvec[i].getbatterlevel()
             << "/" << robvec[i].getMaxBattery()
             << " state=" << stateName(motion[i].state)
             << " offline=" << (offline[i] ? 1 : 0)
             << " req=" << motion[i].assignedRequest
             << " charger=" << motion[i].targetCharger << "\n";
}

void Simulation::printRequests()
{
    cout << "\n--- REQUESTS at t=" << time << " ---\n";
    for (int i = 0; i < reqvec.size(); i++)
        cout << "req " << reqvec[i].getID()
             << " loc=" << reqvec[i].getLocation()
             << " cat=" << catName(reqvec[i].getCat())
             << " urg=" << reqvec[i].getUrgency()
             << " state=" << reqvec[i].getState()
             << " robot=" << reqvec[i].getAssignedRobot()
             << " fail=" << failReasonName(failReason[i]) << "\n";
}

void Simulation::printEnvironment()
{
    cout << "\n--- ENVIRONMENT at t=" << time << " ---\n";
    int blocked = 0;
    for (int i = 0; i < convec.size(); i++)
        if (convec[i].blocked)
            blocked++;
    cout << "locations=" << locvec.size()
         << " connections=" << convec.size()
         << " blocked=" << blocked << "\n";
    for (int i = 0; i < locvec.size(); i++)
        if (locvec[i].type == CHARGING)
            cout << "charger " << locvec[i].id
                 << " up=" << (locvec[i].stationUp ? 1 : 0) << "\n";
}