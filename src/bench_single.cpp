#include <cstdio>
#include <ctime>
#include "dynarray.h"
#include "minheap.h"

const int BIG = 1000000000;
const int ROBOTS = 5;
const int REQUESTS = 20;

unsigned int seed = 7;

int randomInt(int m)
{
    seed = seed * 1103515245u + 12345u;
    return (int)((seed >> 16) % m);
}

// Heap entry: a location and its distance. Ordered by distance, then id.
struct HeapNode
{
    int id;
    int dist;

    HeapNode() { id = -1; dist = BIG; }
    HeapNode(int i, int d) { id = i; dist = d; }

    bool operator<(const HeapNode& o) const
    {
        if (dist != o.dist) return dist < o.dist;
        return id < o.id;
    }
};

// Old way: scan every location to find the closest unfinished one.
void scanSearch(int n, DynArray<int>* nb, DynArray<int>* cs, int src, int* dist)
{
    bool* done = new bool[n + 1];
    for (int i = 0; i <= n; i++)
    {
        dist[i] = BIG;
        done[i] = false;
    }
    dist[src] = 0;

    for (int step = 0; step < n; step++)
    {
        int u = -1;
        for (int i = 1; i <= n; i++)
        {
            if (!done[i] && dist[i] < BIG && (u == -1 || dist[i] < dist[u]))
                u = i;
        }
        if (u == -1)
            break;
        done[u] = true;

        for (int k = 0; k < nb[u].size(); k++)
        {
            int v = nb[u][k];
            int nd = dist[u] + cs[u][k];
            if (nd < dist[v])
                dist[v] = nd;
        }
    }
    delete[] done;
}

// New way: heap finds the closest unfinished location.
void heapSearch(int n, DynArray<int>* nb, DynArray<int>* cs, int src, int* dist)
{
    bool* done = new bool[n + 1];
    for (int i = 0; i <= n; i++)
    {
        dist[i] = BIG;
        done[i] = false;
    }
    dist[src] = 0;

    MinHeap<HeapNode> pq;
    pq.push(HeapNode(src, 0));

    while (!pq.isEmpty())
    {
        HeapNode cur = pq.pop();
        int u = cur.id;
        if (done[u])
            continue;
        done[u] = true;

        for (int k = 0; k < nb[u].size(); k++)
        {
            int v = nb[u][k];
            int nd = dist[u] + cs[u][k];
            if (nd < dist[v])
            {
                dist[v] = nd;
                if (pq.contains(v))
                    pq.updateKey(v, HeapNode(v, nd));
                else
                    pq.push(HeapNode(v, nd));
            }
        }
    }
    delete[] done;
}

int main()
{
    int sizes[] = { 50, 100, 200, 400 };

    printf("%10s %12s %14s %14s %8s\n",
           "locations", "connections", "scan (s)", "heap (s)", "match");

    for (int s = 0; s < 4; s++)
    {
        int n = sizes[s];

        // Build a connected random graph: a tree, then extra roads.
        seed = 7;
        DynArray<int>* nb = new DynArray<int>[n + 1];
        DynArray<int>* cs = new DynArray<int>[n + 1];
        int edges = 0;

        for (int i = 2; i <= n; i++)
        {
            int j = 1 + randomInt(i - 1);
            int c = 1 + randomInt(20);
            nb[i].push_back(j); cs[i].push_back(c);
            nb[j].push_back(i); cs[j].push_back(c);
            edges++;
        }
        while (edges < 2 * n)
        {
            int a = 1 + randomInt(n);
            int b = 1 + randomInt(n);
            if (a == b) continue;
            int c = 1 + randomInt(20);
            nb[a].push_back(b); cs[a].push_back(c);
            nb[b].push_back(a); cs[b].push_back(c);
            edges++;
        }

        // Pick robot and request locations.
        int robot[ROBOTS];
        int request[REQUESTS];
        for (int r = 0; r < ROBOTS; r++)
            robot[r] = 1 + randomInt(n);
        for (int q = 0; q < REQUESTS; q++)
            request[q] = 1 + randomInt(n);

        int* dist = new int[n + 1];
        int* oldCost = new int[ROBOTS * REQUESTS];
        int* newCost = new int[ROBOTS * REQUESTS];

        // Old: one scan search from each robot, for each request.
        clock_t t0 = clock();
        for (int q = 0; q < REQUESTS; q++)
            for (int r = 0; r < ROBOTS; r++)
            {
                scanSearch(n, nb, cs, robot[r], dist);
                oldCost[q * ROBOTS + r] = dist[request[q]];
            }
        double scanTime = (double)(clock() - t0) / CLOCKS_PER_SEC;

        // New: one heap search from each request.
        t0 = clock();
        for (int q = 0; q < REQUESTS; q++)
        {
            heapSearch(n, nb, cs, request[q], dist);
            for (int r = 0; r < ROBOTS; r++)
                newCost[q * ROBOTS + r] = dist[robot[r]];
        }
        double heapTime = (double)(clock() - t0) / CLOCKS_PER_SEC;

        // Check that every robot-to-request cost matches.
        bool same = true;
        for (int i = 0; i < ROBOTS * REQUESTS; i++)
            if (oldCost[i] != newCost[i])
                same = false;

        printf("%10d %12d %14.4f %14.4f %8s\n",
               n, edges, scanTime, heapTime, same ? "yes" : "NO");

        delete[] dist;
        delete[] oldCost;
        delete[] newCost;
        delete[] nb;
        delete[] cs;
    }
    return 0;
}