#include "environment.h"
#include "minheap.h"

// Index in locvec of the location with this id, or -1.
// IDs are 1..n, so index = id - 1.
static int locIndexOf(int id)
{
    if (id < 1 || id > locvec.size())
        return -1;
    return id - 1;
}

// Index in convec of the connection with this id, or -1.
static int connIndexOf(int id)
{
    for (int i = 0; i < convec.size(); i++)
        if (convec[i].id == id)
            return i;
    return -1;
}

// One heap entry: a location and its best known distance.
struct HeapNode
{
    int id;
    int dist;

    HeapNode() { id = -1; dist = INF; }
    HeapNode(int i, int d) { id = i; dist = d; }

    bool operator<(const HeapNode& o) const
    {
        if (dist != o.dist) return dist < o.dist;
        return id < o.id;
    }
};

void Environment::build()
{
    for (int i = 0; i < locvec.size(); i++)
        while (locvec[i].edges.size() > 0)
            locvec[i].edges.pop_back();

    for (int i = 0; i < convec.size(); i++)
    {
        int la = locIndexOf(convec[i].a);
        int lb = locIndexOf(convec[i].b);
        if (la != -1) locvec[la].edges.push_back(convec[i].id);
        if (lb != -1) locvec[lb].edges.push_back(convec[i].id);
    }
}

// Single-source Dijkstra using the heap. dist and prev are indexed by location ID.
void Environment::distancesFrom(int srcId, DynArray<int>& dist, DynArray<int>& prev,
                                bool ignoreBlocks) const
{
    int n = locvec.size();
    DynArray<bool> done;
    dist = DynArray<int>();
    prev = DynArray<int>();

    for (int id = 0; id <= n; id++)
    {
        dist.push_back(INF);
        prev.push_back(-2);        // -2 = unreachable
        done.push_back(false);
    }

    if (locIndexOf(srcId) == -1)
        return;

    dist[srcId] = 0;
    prev[srcId] = -1;              // -1 = the source

    MinHeap<HeapNode> pq;
    pq.push(HeapNode(srcId, 0));

    while (!pq.isEmpty())
    {
        HeapNode cur = pq.pop();
        int u = cur.id;
        if (done[u])
            continue;
        done[u] = true;

        const Location& lu = locvec[locIndexOf(u)];
        for (int k = 0; k < lu.edges.size(); k++)
        {
            int ci = connIndexOf(lu.edges[k]);
            if (ci == -1)
                continue;
            const Connection& c = convec[ci];
            if (c.blocked && !ignoreBlocks)
                continue;

            int v = (c.a == u) ? c.b : c.a;
            int nd = dist[u] + c.cost;
            if (nd < dist[v])
            {
                dist[v] = nd;
                prev[v] = u;
                if (pq.contains(v))
                    pq.updateKey(v, HeapNode(v, nd));
                else
                    pq.push(HeapNode(v, nd));
            }
        }
    }
}

// Follows prev from fromId back to the source, stores the path in travel order,
// and returns the total cost (-1 if unreachable).
int Environment::pathTo(int fromId, const DynArray<int>& prev, DynArray<int>& path) const
{
    path = DynArray<int>();
    if (fromId < 0 || fromId >= prev.size() || prev[fromId] == -2)
        return -1;

    DynArray<int> reversed;
    int cur = fromId;
    while (cur != -1)
    {
        reversed.push_back(cur);
        cur = prev[cur];
    }
    for (int i = reversed.size() - 1; i >= 0; i--)
        path.push_back(reversed[i]);

    int total = 0;
    for (int i = 0; i + 1 < path.size(); i++)
        total += edgeCost(path[i], path[i + 1]);
    return total;
}

int Environment::nearestChargerCost(const DynArray<int>& dist, bool onlyUp) const
{
    int best = -1;
    for (int i = 0; i < locvec.size(); i++)
    {
        const Location& loc = locvec[i];
        if (loc.type != CHARGING) continue;
        if (onlyUp && !loc.stationUp) continue;
        if (loc.id >= dist.size() || dist[loc.id] >= INF) continue;
        if (best == -1 || dist[loc.id] < best)
            best = dist[loc.id];
    }
    return best;
}

int Environment::edgeCost(int locA, int locB) const
{
    int best = -1;
    for (int i = 0; i < convec.size(); i++)
    {
        const Connection& c = convec[i];
        bool match = (c.a == locA && c.b == locB) || (c.a == locB && c.b == locA);
        if (match && (best == -1 || c.cost < best))
            best = c.cost;
    }
    return best;
}

bool Environment::setBlocked(int connId, bool blocked)
{
    int ci = connIndexOf(connId);
    if (ci == -1) return false;
    convec[ci].blocked = blocked;
    return true;
}

bool Environment::setStationUp(int locId, bool up)
{
    int li = locIndexOf(locId);
    if (li == -1) return false;
    locvec[li].stationUp = up;
    return true;
}