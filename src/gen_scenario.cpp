#include <cstdio>
#include <cstdlib>

unsigned int rngState = 1;

// Returns a number from 0 to maxValue-1. The same seed gives the same sequence.
int randomInt(int maxValue)
{
    rngState = rngState * 1103515245u + 12345u;
    return (int)((rngState >> 16) % maxValue);
}

int main(int argc, char* argv[])
{
    if (argc != 7)
    {
        fprintf(stderr, "Usage: gen_scenario locations connections robots requests steps seed\n");
        return 1;
    }

    int L = atoi(argv[1]);
    int C = atoi(argv[2]);
    int R = atoi(argv[3]);
    int Q = atoi(argv[4]);
    int S = atoi(argv[5]);
    rngState = (unsigned int)atoi(argv[6]);

    if (L < 2 || C < L - 1 || S < 10)
    {
        fprintf(stderr, "Need locations >= 2, connections >= locations - 1, steps >= 10\n");
        return 1;
    }

    printf("# Generated scenario\n");
    printf("SCENARIO generated\n");
    printf("PARAM max_steps %d\n", S);
    printf("PARAM speed 4\n");
    printf("PARAM battery_per_cost_unit 1\n");
    printf("PARAM battery_per_work_step 2\n");
    printf("PARAM recharge_per_step 10\n\n");

    const char* types[] = { "JUNCTION", "BUILDING", "HOSPITAL", "DEPOT" };
    printf("LOCATIONS %d\n", L);
    for (int i = 1; i <= L; i++)
    {
        const char* type;
        if (i == 1)
            type = "COMMAND";
        else if (i == 2 || i % 10 == 0)
            type = "CHARGING";
        else
            type = types[randomInt(4)];
        printf("%d L%d %s\n", i, i, type);
    }
    printf("\n");

    printf("CONNECTIONS %d\n", C);
    int id = 1;
    for (int i = 2; i <= L; i++)
    {
        int j = 1 + randomInt(i - 1);
        int cost = 1 + randomInt(20);
        printf("%d %d %d %d OPEN\n", id, j, i, cost);
        id++;
    }
    while (id <= C)
    {
        int a = 1 + randomInt(L);
        int b = 1 + randomInt(L);
        if (a == b)
            continue;
        int cost = 1 + randomInt(20);
        printf("%d %d %d %d OPEN\n", id, a, b, cost);
        id++;
    }
    printf("\n");

    const char* caps[] = { "MEDICAL", "FIRE", "SUPPLY", "SEARCH", "GENERAL" };
    printf("ROBOTS %d\n", R);
    for (int i = 1; i <= R; i++)
    {
        int start = 1 + randomInt(L);
        int cap = randomInt(5);
        printf("%d %d %s 100 100\n", i, start, caps[cap]);
    }
    printf("\n");

    const char* cats[] = { "MEDICAL", "FIRE", "SUPPLY", "SEARCH" };
    printf("REQUESTS %d\n", Q);
    for (int i = 1; i <= Q; i++)
    {
        int reportTime = randomInt(S);
        int loc = 1 + randomInt(L);
        int cat = randomInt(4);
        int urgency = 1 + randomInt(5);
        int duration = 2 + randomInt(8);
        printf("%d %d %d %s %d %d\n", i, reportTime, loc, cats[cat], urgency, duration);
    }
    printf("\n");

    // CHECK this events format against scenario_provided.txt and change it if needed.
    int E = S / 25;
    printf("EVENTS %d\n", E);
    int lastBlocked = 1;
    for (int k = 0; k < E; k++)
    {
        int t = (k + 1) * S / (E + 1);
        if (k % 4 == 0)
        {
            lastBlocked = 1 + randomInt(C);
            printf("%d BLOCK %d\n", t, lastBlocked);
        }
        else if (k % 4 == 1)
        {
            printf("%d UNBLOCK %d\n", t, lastBlocked);
        }
        else if (k % 4 == 2)
        {
            printf("%d STATION_DOWN 2\n", t);
        }
        else
        {
            printf("%d STATION_UP 2\n", t);
        }
    }

    printf("\nEND\n");
    return 0;
}