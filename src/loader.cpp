#include"loader.h"
#include"type.h"


bool loadScenario(const char* filename)
{
    ifstream file(filename);
    string line;
    while(getline(file,line))
    { 
        string key1="def",num;
        int numint;
        stringstream ss(line);
        getline(ss,key1,' ');
        if(key1 =="def"|| key1=="#")
        continue;
        else if(key1=="PARAM")
        {
            Paramparser(ss);
            
        }
        else if(key1=="LOCATIONS")
        {
            getline(ss,num,' ');
            numint = stoi(num);
            locparser(file,numint);
            
        }
        else if(key1=="CONNECTIONS")
        {
            getline(ss,num,' ');
            numint = stoi(num);
            connectionparser(file,numint);
            
        }
        else if(key1=="ROBOTS")
        {
            getline(ss,num,' ');
            numint = stoi(num);
            robotparser(file,numint);
            
        }
        else if(key1=="REQUESTS")
        {
            getline(ss,num,' ');
            numint = stoi(num);
            requestparser(file,numint);
            
        }
        else if(key1=="EVENTS")
        {
            getline(ss,num,' ');
            numint = stoi(num);
            eventparser(file,numint);
    
        }

    }
}