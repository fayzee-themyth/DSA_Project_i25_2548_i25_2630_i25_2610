#ifndef SIM_RULES_H
#define SIM_RULES_H

#include "type.h"
#include "robot.h"
#include "request.h"
#include "dynarray.h"

/*
sim_rules contains  pure decision rules.
*/

// event ordering
void sortEventsByTime(DynArray<Event> &events);      // stable insertion sort
int computeLastUnblockTime(DynArray<Event> &events); // -1 if no UNBLOCK

//  capability
bool capabilityMatches(int robotCap, int requestCat);

//  battery reserve
int requiredBattery(int tripCost, int chargerCost, int duration, int bpc, int bpw);
bool canAffordMission(int battery, int tripCost, int chargerCost,
                      int duration, int bpc, int bpw);

//  robot choice means  lowest cost but of tie then we will consder which robot has the lower id
bool betterCandidate(int cost, int id, int bestCost, int bestId);

bool unreachablePermanent(bool anyReachable, int currentStep, int lastUnblockTime);

// post-job charging threshold
bool needsRecharge(int battery, int maxBattery);

bool requestIsOpen(int state);

#endif