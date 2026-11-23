#include "sim_rules.h"

// insertion sort
void sortEventsByTime(DynArray<Event> &events)
{
    int n = events.size();
    for (int i = 1; i < n; i++)
    {
        Event key = events[i];
        int j = i - 1;
        while (j >= 0 && events[j].time > key.time)
        {
            events[j + 1] = events[j];
            j--;
        }
        events[j + 1] = key;
    }
}

int computeLastUnblockTime(DynArray<Event> &events)
{
    int last = -1;
    for (int i = 0; i < events.size(); i++)
    {
        if (events[i].type == EV_UNBLOCK && events[i].time > last)
            last = events[i].time;
    }
    return last;
}

bool capabilityMatches(int robotCap, int requestCat)
{
    if (robotCap == CAP_GENERAL)
        return true;
    return robotCap == requestCat;
}

int requiredBattery(int tripCost, int chargerCost, int duration, int bpc, int bpw)
{
    int charger = (chargerCost < 0) ? 0 : chargerCost;
    return (tripCost + charger) * bpc + duration * bpw;
}

bool canAffordMission(int battery, int tripCost, int chargerCost,
                      int duration, int bpc, int bpw)
{
    return battery >= requiredBattery(tripCost, chargerCost, duration, bpc, bpw);
}

bool betterCandidate(int cost, int id, int bestCost, int bestId)
{
    if (bestId < 0)
        return true;
    if (cost != bestCost)
        return cost < bestCost;
    return id < bestId;
}

bool unreachablePermanent(bool anyReachable, int currentStep, int lastUnblockTime)
{
    return (!anyReachable) && (currentStep > lastUnblockTime);
}

bool needsRecharge(int battery, int maxBattery)
{
    return battery * 5 < maxBattery;
}

bool requestIsOpen(int state)
{
    return state == REQ_PENDING || state == REQ_ASSIGNED || state == REQ_IN_PROGRESS;
}