#include "environment.h"
#include "loader.h"
#include <iostream>
using namespace std;

void checkInt(const char *name, int got, int expected)
{
    cout << name << " = " << got << " (expected " << expected << ")  "
         << (got == expected ? "ok" : "FAIL") << "\n";
}

int main()
{
    if (!loadScenario("data/scenario_provided.txt"))
    {
        cout << "LOAD FAILED\n";
        return 1;
    }
    Environment env;
    env.build();

    checkInt("locations", locvec.size(), 56);
    checkInt("connections", convec.size(), 117);
    checkInt("loc1 edge count", locvec[0].edges.size(), 2);

    DynArray<int> dist, prev, path;

    env.distancesFrom(3, dist, prev);
    checkInt("dist[3] source", dist[3], 0);
    checkInt("dist[2]", dist[2], 8);
    checkInt("dist[1]", dist[1], 16);

    int cost = env.pathTo(1, prev, path);
    cout << "path: ";
    for (int i = 0; i < path.size(); i++)
        cout << path[i] << " ";
    cout << "\n";
    checkInt("path cost", cost, 16);
    checkInt("path[0] = robot loc", path[0], 1);
    checkInt("path last = request loc", path[path.size() - 1], 3);

    env.distancesFrom(13, dist, prev);
    checkInt("dist[7] all roads blocked", dist[7], INF);
    checkInt("nearest working charger from 13", env.nearestChargerCost(dist, true), 4);
    env.distancesFrom(13, dist, prev, true);
    checkInt("dist[7] ignoreBlocks", dist[7], 4);
    return 0;
}