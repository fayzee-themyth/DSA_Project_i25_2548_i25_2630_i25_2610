#include "sim_types.h"

const char *stateName(int s)
{
    if (s == RS_AVAILABLE)
        return "Available";
    if (s == RS_TRAVELLING)
        return "Travelling";
    if (s == RS_PERFORMING)
        return "Performing";
    if (s == RS_RETURNING)
        return "Returning";
    if (s == RS_RECHARGING)
        return "Recharging";
    if (s == RS_UNAVAILABLE)
        return "Unavailable";
    return "Unknown";
}

const char *failReasonName(int r)
{
    if (r == FR_NO_CAPABLE_ROBOT)
        return "no_capable_robot";
    if (r == FR_ENERGY_INFEASIBLE)
        return "energy_infeasible";
    if (r == FR_UNREACHABLE)
        return "unreachable";
    return "none";
}