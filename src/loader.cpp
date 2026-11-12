#include"loader.h"
#include"type.h"

//TO BE DONE IS THE ORDER BOOLS !!!!!!!
bool loadScenario(const char* filename)
{
    ifstream file(filename);
    if(!file) return false;
    string line;
    while(getline(file,line))
    {
        string key1="", num="";
        int numint;
        stringstream ss(line);
        ss >> key1;
        if(key1 == "" || key1[0] == '#')
            continue;
        else if(key1 == "END")
            break;
        else if(key1 == "PARAM")
        {
            Paramparser(ss);
        }
        else if(key1 == "LOCATIONS")
        {
            ss >> num;
            numint = stoi(num);
            locationparser(file,numint);
        }
        else if(key1 == "CONNECTIONS")
        {
            ss >> num;
            numint = stoi(num);
            connectionparser(file,numint);
        }
        else if(key1 == "ROBOTS")
        {
            ss >> num;
            numint = stoi(num);
            robotparser(file,numint);
        }
        else if(key1 == "REQUESTS")
        {
            ss >> num;
            numint = stoi(num);
            requestparser(file,numint);
        }
        else if(key1 == "EVENTS")
        {
            ss >> num;
            numint = stoi(num);
            eventparser(file,numint);
        }
    }
    return true;
}