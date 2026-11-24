#include "sim_rules.h"
#include <iostream>
using namespace std;

void checkInt(const char* name, int got, int expected)
{
    cout << name << " = " << got << (got == expected ? "  ok" : "  FAIL") << "\n";
}
void checkBool(const char* name, bool got, bool expected)
{
    cout << name << " = " << (got ? 1 : 0) << (got == expected ? "  ok" : "  FAIL") << "\n";
}

int main()
{
    DynArray<Event> ev;
    ev.push_back(Event(90,  EV_UNBLOCK, 3,  -1));
    ev.push_back(Event(20,  EV_BLOCK,   22, -1));
    ev.push_back(Event(60,  EV_UNBLOCK, 11, -1));
    ev.push_back(Event(20,  EV_BLOCK,   99, -1));
    ev.push_back(Event(210, EV_UNBLOCK, 9,  -1));
    sortEventsByTime(ev);
    cout << "sorted: ";
    for (int i = 0; i < ev.size(); i++) cout << ev[i].time << ":" << ev[i].arg1 << " ";
    cout << "\n";
    checkInt("lastUnblockTime", computeLastUnblockTime(ev), 210);

    DynArray<Event> noUnblock;
    noUnblock.push_back(Event(10, EV_BLOCK, 1, -1));
    checkInt("lastUnblockTime(none)", computeLastUnblockTime(noUnblock), -1);

    checkBool("FIRE->MEDICAL",      capabilityMatches(CAP_FIRE,    CAT_MEDICAL), false);
    checkBool("GENERAL->MEDICAL",   capabilityMatches(CAP_GENERAL, CAT_MEDICAL), true);
    checkBool("MEDICAL->MEDICAL",   capabilityMatches(CAP_MEDICAL, CAT_MEDICAL), true);
    checkBool("SEARCH->FIRE",       capabilityMatches(CAP_SEARCH,  CAT_FIRE),    false);

    checkInt("required(10,5,7)",  requiredBattery(10,  5, 7, 1, 2), 29);
    checkInt("required(10,-1,7)", requiredBattery(10, -1, 7, 1, 2), 24);
    checkInt("required(0,0,4)",   requiredBattery(0,   0, 4, 1, 2), 8);
    checkBool("afford battery=29", canAffordMission(29, 10, 5, 7, 1, 2), true);
    checkBool("afford battery=28", canAffordMission(28, 10, 5, 7, 1, 2), false);

    checkBool("cheaper wins",         betterCandidate(5, 3, 7,  1), true);
    checkBool("tie higher id loses",  betterCandidate(7, 3, 7,  1), false);
    checkBool("tie lower id wins",    betterCandidate(7, 1, 7,  3), true);
    checkBool("first candidate",      betterCandidate(9, 4, 0, -1), true);

    checkBool("F3 after last unblock", unreachablePermanent(false, 211, 210), true);
    checkBool("F3 waits before",       unreachablePermanent(false,  60, 210), false);
    checkBool("F3 reachable",          unreachablePermanent(true,  300, 210), false);

    checkBool("19/100 needs charge", needsRecharge(19, 100), true);
    checkBool("20/100 no charge",    needsRecharge(20, 100), false);
    checkBool("0/100 needs charge",  needsRecharge(0,  100), true);

    checkBool("PENDING open",      requestIsOpen(REQ_PENDING),     true);
    checkBool("ASSIGNED open",     requestIsOpen(REQ_ASSIGNED),    true);
    checkBool("IN_PROGRESS open",  requestIsOpen(REQ_IN_PROGRESS), true);
    checkBool("COMPLETED closed",  requestIsOpen(REQ_COMPLETED),   false);
    checkBool("FAILED closed",     requestIsOpen(REQ_FAILED),      false);
    return 0;
}