#include "loader.h"
#include "type.h"

bool loadError(string msg);
bool toInt(string s, int &out);
extern int lineNo;
extern int paramMask;

bool paramb = false, locatb = false, connecb = false, rob = false, reqb = false, evenb = false;
void orderissue(string scenario)
{
    cerr << "Issues in the order of parameters in the scenario file: " << scenario << endl;
}
bool loadScenario(const char *filename)
{
    ifstream file(filename);
    if (!file)
    {
        cerr << "Cannot open file: " << filename << endl;
        return false;
    }
    lineNo = 0;
    paramMask = 0;
    paramb = false;
    locatb = false;
    connecb = false;
    rob = false;
    reqb = false;
    evenb = false;
    bool sawEnd = false;
    string line;
    while (getline(file, line))
    {
        lineNo++;
        string key1 = "", num = "";
        int numint;
        stringstream ss(line);
        ss >> key1;
        if (key1 == "" || key1[0] == '#')
            continue;
        else if (key1 == "END")
        {
            sawEnd = true;
            break;
        }
        else if (key1 == "SCENARIO")
            continue;
        else if (key1 == "PARAM")
        {
            if (locatb == false && connecb == false && rob == false && reqb == false && evenb == false)
            {
                if (!Paramparser(ss))
                    return false;
                paramb = true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if (key1 == "LOCATIONS")
        {
            ss >> num;
            if (!toInt(num, numint) || numint < 0)
                return loadError("LOCATIONS needs a count, found '" + num + "'");
            if (locatb == false && connecb == false && rob == false && reqb == false && evenb == false)
            {
                if (!locationparser(file, numint))
                    return false;
                locatb = true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if (key1 == "CONNECTIONS")
        {
            ss >> num;
            if (!toInt(num, numint) || numint < 0)
                return loadError("CONNECTIONS needs a count, found '" + num + "'");
            if (connecb == false && rob == false && reqb == false && evenb == false)
            {
                if (!connectionparser(file, numint))
                    return false;
                connecb = true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if (key1 == "ROBOTS")
        {
            ss >> num;
            if (!toInt(num, numint) || numint < 0)
                return loadError("ROBOTS needs a count, found '" + num + "'");
            if (rob == false && reqb == false && evenb == false)
            {
                if (!robotparser(file, numint))
                    return false;
                rob = true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if (key1 == "REQUESTS")
        {
            ss >> num;
            if (!toInt(num, numint) || numint < 0)
                return loadError("REQUESTS needs a count, found '" + num + "'");
            if (reqb == false && evenb == false)
            {
                if (!requestparser(file, numint))
                    return false;
                reqb = true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if (key1 == "EVENTS")
        {
            ss >> num;
            if (!toInt(num, numint) || numint < 0)
                return loadError("EVENTS needs a count, found '" + num + "'");
            if (evenb == false)
            {
                if (!eventparser(file, numint))
                    return false;
                evenb = true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if (toInt(key1, numint))
        {
            return loadError("extra record '" + key1 + "' after the declared count of the previous section");
        }
        else
        {
            cerr << "Line " << lineNo << ": warning: unknown keyword '" << key1 << "' ignored" << endl;
        }
    }
    if (!sawEnd)
        return loadError("file ended without END");
    if (!locatb)
        return loadError("missing LOCATIONS section");
    if (!connecb)
        return loadError("missing CONNECTIONS section");
    if (!rob)
        return loadError("missing ROBOTS section");
    if (!reqb)
        return loadError("missing REQUESTS section");
    if (paramMask != 31)
        return loadError("one or more PARAM lines are missing (need max_steps, speed, battery_per_cost_unit, battery_per_work_step, recharge_per_step)");
    return true;
}