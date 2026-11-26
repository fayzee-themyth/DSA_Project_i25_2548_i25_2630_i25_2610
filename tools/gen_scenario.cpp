// Standalone generator. NOT part of src/ (has its own main).
// build: g++ -std=c++11 tools/gen_scenario.cpp -o gen_scenario.exe
// run:   gen_scenario <loc> <conn> <robots> <req> <steps> <seed> <outfile>
#include <iostream>
#include <fstream>
#include <cstdlib>
using namespace std;

static unsigned long long S = 88172645463325252ULL;
static int rnd(int n)
{
    S ^= S << 13;
    S ^= S >> 7;
    S ^= S << 17;
    return (int)(S % (unsigned long long)n);
}

int main(int argc, char **argv)
{
    if (argc < 8)
    {
        cout << "usage: gen_scenario <loc> <conn> <robots> <req> <steps> <seed> <outfile>\n";
        return 1;
    }
    int L = atoi(argv[1]), C = atoi(argv[2]), R = atoi(argv[3]);
    int Q = atoi(argv[4]), T = atoi(argv[5]);
    S = 88172645463325252ULL + (unsigned long long)atoi(argv[6]) * 1000003ULL;
    const char *outpath = argv[7];

    if (L < 4 || C < L - 1)
    {
        cout << "need loc>=4 and conn>=loc-1\n";
        return 1;
    }

    ofstream f(outpath);
    if (!f)
    {
        cout << "cannot write " << outpath << "\n";
        return 1;
    }

    f << "# generated scenario\nSCENARIO generated\n";
    f << "PARAM max_steps " << T << "\n";
    f << "PARAM speed 2\n";
    f << "PARAM battery_per_cost_unit 1\n";
    f << "PARAM battery_per_work_step 2\n";
    f << "PARAM recharge_per_step 8\n";

    const char *types[] = {"JUNCTION", "BUILDING", "HOSPITAL", "DEPOT", "COMMAND"};
    f << "LOCATIONS " << L << "\n";
    for (int i = 1; i <= L; i++)
    {
        if (i % 8 == 0)
            f << i << " Charging_" << i << " CHARGING\n";
        else
            f << i << " Node_" << i << " " << types[i % 5] << "\n";
    }

    // spanning chain guarantees connectivity; extras may be blocked
    f << "CONNECTIONS " << C << "\n";
    int id = 1;
    for (int i = 1; i < L; i++, id++)
        f << id << " " << i << " " << (i + 1) << " " << (1 + rnd(9)) << " OPEN\n";

    int extraStart = id;
    while (id <= C)
    {
        int a = 1 + rnd(L), b = 1 + rnd(L);
        if (a == b)
            continue;
        int cost = 1 + rnd(9);
        const char *st = (rnd(100) < 8) ? "BLOCKED" : "OPEN";
        f << id << " " << a << " " << b << " " << cost << " " << st << "\n";
        id++;
    }
    int extraCount = C - extraStart + 1;

    const char *caps[] = {"MEDICAL", "FIRE", "SUPPLY", "SEARCH", "GENERAL"};
    f << "ROBOTS " << R << "\n";
    for (int i = 1; i <= R; i++)
    {
        int mx = 120 + rnd(5) * 20;
        int ini = mx - rnd(30);
        f << i << " " << (1 + rnd(L)) << " " << caps[(i - 1) % 5]
          << " " << mx << " " << ini << "\n";
    }

    const char *cats[] = {"MEDICAL", "FIRE", "SUPPLY", "SEARCH"};
    f << "REQUESTS " << Q << "\n";
    for (int i = 1; i <= Q; i++)
    {
        int rt = rnd((T * 7) / 10 + 1);
        f << i << " " << rt << " " << (1 + rnd(L)) << " " << cats[(i - 1) % 4]
          << " " << (1 + rnd(5)) << " " << (2 + rnd(7)) << "\n";
    }

    int E = (Q / 4 > 12) ? Q / 4 : 12;
    f << "EVENTS " << E << "\n";
    for (int i = 0; i < E; i++)
    {
        int t = 1 + rnd(T - 2);
        int kind = i % 6;
        if (extraCount > 0 && (kind == 0 || kind == 1))
        {
            int cid = extraStart + rnd(extraCount);
            f << t << (kind == 0 ? " BLOCK " : " UNBLOCK ") << cid << "\n";
        }
        else if (kind == 2 || kind == 3)
        {
            int loc = 8 * (1 + rnd(L / 8 > 0 ? L / 8 : 1));
            if (loc > L)
                loc = L;
            f << t << (kind == 2 ? " STATION_DOWN " : " STATION_UP ") << loc << "\n";
        }
        else if (kind == 4)
            f << t << " SET_URGENCY " << (1 + rnd(Q)) << " 5\n";
        else
            f << t << (rnd(2) ? " ROBOT_OFFLINE " : " ROBOT_ONLINE ") << (1 + rnd(R)) << "\n";
    }
    f << "END\n";
    f.close();
    cout << "wrote " << outpath << " : " << L << " loc, " << C << " conn, "
         << R << " robots, " << Q << " requests, " << T << " steps, " << E << " events\n";
    return 0;
}