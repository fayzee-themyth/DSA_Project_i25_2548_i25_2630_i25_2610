#include <cstdio>
#include <ctime>
#include "environment.h"

const int QUERIES = 200;
unsigned int seedState = 7;

int randomInt(int maxValue)
{
    seedState = seedState * 1103515245u + 12345u;
    return (int)((seedState >> 16) % maxValue);
}

// A connected random graph: a tree first, then extra roads.
void buildGraph(Environment& env, int L, int C)
{
    for (int i = 1; i <= L; i++)
        env.addLocation(i, i % 10 == 0);

    int id = 1;
    for (int i = 2; i <= L; i++)
    {
        int j = 1 + randomInt(i - 1);
        int cost = 1 + randomInt(20);
        env.addConnection(id, j, i, cost);
        id++;
    }
    while (id <= C)
    {
        int a = 1 + randomInt(L);
        int b = 1 + randomInt(L);
        int cost = 1 + randomInt(20);
        if (a != b && env.addConnection(id, a, b, cost))
            id++;
    }
}

int main()
{
    int sizes[] = { 50, 100, 200, 400 };

    printf("%10s %12s %14s %14s %8s\n",
           "locations", "connections", "linear (s)", "heap (s)", "match");

    for (int s = 0; s < 4; s++)
    {
        int L = sizes[s];
        int C = 2 * L;

        seedState = 7;
        Environment env;
        buildGraph(env, L, C);

        int from[QUERIES];
        int to[QUERIES];
        for (int q = 0; q < QUERIES; q++)
        {
            from[q] = 1 + randomInt(L);
            to[q] = 1 + randomInt(L);
        }

        DynArray<int> path;
        long long sumLinear = 0;
        long long sumHeap = 0;

        clock_t t0 = clock();
        for (int q = 0; q < QUERIES; q++)
            sumLinear += env.shortestPath(from[q], to[q], path, false);
        double linearTime = (double)(clock() - t0) / CLOCKS_PER_SEC;

        t0 = clock();
        for (int q = 0; q < QUERIES; q++)
            sumHeap += env.shortestPath(from[q], to[q], path, true);
        double heapTime = (double)(clock() - t0) / CLOCKS_PER_SEC;

        printf("%10d %12d %14.4f %14.4f %8s\n",
               L, C, linearTime, heapTime, sumLinear == sumHeap ? "yes" : "NO");
    }
    return 0;
}