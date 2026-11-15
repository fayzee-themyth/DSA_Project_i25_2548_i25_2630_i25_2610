#include "environment.h"

int Environment::lookup(const DynArray<int>& table, int id)
{
    if (id < 0 || id >= table.size())
        return -1;
    return table[id];
}

void Environment::setSlot(DynArray<int>& table, int id, int value)
{
    while (table.size() <= id)
        table.push_back(-1);
    table[id] = value;
}

int Environment::findLocation(int id) const
{
    return lookup(idToIndex, id);
}

bool Environment::addLocation(int id, bool charger)
{
    if (id < 0 || findLocation(id) != -1)
        return false;                  // bad or duplicate ID

    Location loc;
    loc.id = id;
    loc.charger = charger;
    loc.stationUp = true;
    locs.push_back(loc);

    setSlot(idToIndex, id, locs.size() - 1);
    return true;
}

bool Environment::addConnection(int id, int a, int b, int cost)
{
    if (id < 0 || cost <= 0 || a == b)
        return false;
    if (lookup(connIdToIndex, id) != -1)
        return false;

    int ia = findLocation(a);
    int ib = findLocation(b);
    if (ia == -1 || ib == -1)
        return false;                  // unknown location

    Connection c;
    c.id = id;
    c.a = ia;
    c.b = ib;
    c.cost = cost;
    c.blocked = false;
    conns.push_back(c);

    int ci = conns.size() - 1;
    setSlot(connIdToIndex, id, ci);
    locs[ia].roads.push_back(ci);      // both ends know about this road
    locs[ib].roads.push_back(ci);
    return true;
}

bool Environment::setBlocked(int connId, bool blocked)
{
    int ci = lookup(connIdToIndex, connId);
    if (ci == -1)
        return false;
    conns[ci].blocked = blocked;
    return true;
}

bool Environment::setStationUp(int locId, bool up)
{
    int li = findLocation(locId);
    if (li == -1 || !locs[li].charger)
        return false;
    locs[li].stationUp = up;
    return true;
}

// Tries every road from u. If a road gives a shorter way to a neighbour, update it.
void Environment::relax(int u, DynArray<int>& dist, DynArray<int>& prev, MinHeap<Item>* pq)
{
    for (int k = 0; k < locs[u].roads.size(); k++)
    {
        int ci = locs[u].roads[k];
        Connection& c = conns[ci];
        if (c.blocked)
            continue;

        int v = (c.a == u) ? c.b : c.a;     // the other end of the road
        int newDist = dist[u] + c.cost;

        if (newDist < dist[v])
        {
            dist[v] = newDist;
            prev[v] = u;
            if (pq != nullptr)
            {
                Item it;
                it.dist = newDist;
                it.loc = v;
                pq->push(it);
            }
        }
    }
}

// Dijkstra from src. Stops early when target is reached (target = -1 means no stop).
void Environment::runSearch(int src, int target, bool useHeap,
                            DynArray<int>& dist, DynArray<int>& prev)
{
    int n = locs.size();
    DynArray<bool> done;

    for (int i = 0; i < n; i++)
    {
        dist.push_back(INF);
        prev.push_back(-1);
        done.push_back(false);
    }
    dist[src] = 0;

    if (useHeap)
    {
        MinHeap<Item> pq;
        Item start;
        start.dist = 0;
        start.loc = src;
        pq.push(start);

        while (!pq.isEmpty())
        {
            Item cur = pq.pop();
            int u = cur.loc;
            if (done[u])
                continue;              // an old, worse entry; skip it
            done[u] = true;
            if (u == target)
                break;
            relax(u, dist, prev, &pq);
        }
    }
    else
    {
        for (int step = 0; step < n; step++)
        {
            // find the unvisited location with the smallest distance
            int u = -1;
            for (int i = 0; i < n; i++)
            {
                if (!done[i] && dist[i] < INF && (u == -1 || dist[i] < dist[u]))
                    u = i;
            }
            if (u == -1)
                break;                 // nothing else is reachable
            done[u] = true;
            if (u == target)
                break;
            relax(u, dist, prev, nullptr);
        }
    }
}

// Follows prev from target back to the start, then stores the IDs in order.
void Environment::buildPath(int target, const DynArray<int>& prev, DynArray<int>& path)
{
    DynArray<int> backwards;
    int cur = target;
    while (cur != -1)
    {
        backwards.push_back(locs[cur].id);
        cur = prev[cur];
    }

    path.clear();
    for (int i = backwards.size() - 1; i >= 0; i--)
        path.push_back(backwards[i]);
}

int Environment::shortestPath(int fromId, int toId, DynArray<int>& path, bool useHeap)
{
    path.clear();
    int from = findLocation(fromId);
    int to = findLocation(toId);
    if (from == -1 || to == -1)
        return -1;

    DynArray<int> dist;
    DynArray<int> prev;
    runSearch(from, to, useHeap, dist, prev);

    if (dist[to] >= INF)
        return -1;

    buildPath(to, prev, path);
    return dist[to];
}

int Environment::nearestCharger(int fromId, DynArray<int>& path)
{
    path.clear();
    int from = findLocation(fromId);
    if (from == -1)
        return -1;

    DynArray<int> dist;
    DynArray<int> prev;
    runSearch(from, -1, true, dist, prev);   // search everywhere, use the heap

    int best = -1;
    for (int i = 0; i < locs.size(); i++)
    {
        if (!locs[i].charger || !locs[i].stationUp)
            continue;
        if (dist[i] >= INF)
            continue;
        if (best == -1 || dist[i] < dist[best])
            best = i;
    }

    if (best == -1)
        return -1;

    buildPath(best, prev, path);
    return locs[best].id;
}