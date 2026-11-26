#include <iostream>
#include <fstream>
#include <ctime>
#include <string>
#include "environment.h"
#include "loader.h"
#include "simulation.h"
#include "validate.h"
using namespace std;

static void usage()
{
    cout << "usage:\n"
         << "  rescue <scenario>            run all, write log.txt, print statistics\n"
         << "  rescue <scenario> debug      also dump final robots/requests/environment\n"
         << "  rescue <scenario> step       interactive: one time step at a time\n";
}

int main(int argc, char **argv)
{
    if (argc < 2)
    {
        usage();
        return 1;
    }
    const char *path = argv[1];
    string mode = (argc > 2) ? argv[2] : "run";

    if (!loadScenario(path))
    {
        cout << "ERROR: scenario rejected by the loader: " << path << " (see messages above)\n";
        return 1;
    }
    cout << "loaded: " << locvec.size() << " locations, " << convec.size()
         << " connections, " << robvec.size() << " robots, "
         << reqvec.size() << " requests, " << Eventvec.size() << " events\n";

    if (!validateScenario())
    {
        cout << "ERROR: scenario is invalid, aborting\n";
        return 1;
    }

    Environment env;
    Simulation sim;
    if (!sim.init(&env))
    {
        cout << "ERROR: simulation init failed\n";
        return 1;
    }

    ofstream out("log.txt");
    if (out)
        sim.setStream(out);

    clock_t t0 = clock();

    if (mode == "step")
    {
        cout << "commands: <Enter>=1 step  a=run all  r=robots  q=requests  e=environment  x=quit\n";
        string cmd;
        while (true)
        {
            cout << "t=" << sim.getTime() << "> ";
            if (!getline(cin, cmd))
                break;
            if (cmd == "x")
                break;
            else if (cmd == "r")
                sim.printRobots();
            else if (cmd == "q")
                sim.printRequests();
            else if (cmd == "e")
                sim.printEnvironment();
            else if (cmd == "a")
            {
                sim.runAll();
                cout << "finished at t=" << sim.getTime() << "\n";
            }
            else
            {
                if (sim.isFinished())
                {
                    cout << "simulation already finished\n";
                    continue;
                }
                sim.step();
                cout << "step done, now t=" << sim.getTime() << "\n";
            }
        }
    }
    else
    {
        sim.runAll();
    }

    double secs = (double)(clock() - t0) / CLOCKS_PER_SEC;
    if (out)
    {
        out.flush();
        out.close();
    }

    sim.printSummary();
    cout << "execution time     : " << secs << " s\n";
    if (mode == "debug")
    {
        sim.printRobots();
        sim.printRequests();
        sim.printEnvironment();
    }
    cout << "log written to log.txt\n";
    return 0;
}