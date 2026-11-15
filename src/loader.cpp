#include"loader.h"
#include"type.h"

//TO BE DONE IS THE ORDER BOOLS !!!!!!!
bool paramb=false,locatb=false,connecb=false,rob=false,reqb=false,evenb=false;
void orderissue(string scenario)
{
    cerr<<"Issues in the order of parameters in the scenario file: "<<scenario<<endl;
}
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
            if(paramb==false&&locatb==false&&connecb==false&&rob==false&&reqb==false&&evenb==false)
            {
                if(!Paramparser(ss))
                return false;
                paramb=true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if(key1 == "LOCATIONS")
        {
            ss >> num;
            numint = stoi(num);
            if(locatb==false&&connecb==false&&rob==false&&reqb==false&&evenb==false)
            {
                if(!locationparser(file,numint))
                    return false;
                locatb=true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if(key1 == "CONNECTIONS")
        {
            ss >> num;
            numint = stoi(num);
            if(connecb==false&&rob==false&&reqb==false&&evenb==false)
            {
                if(!connectionparser(file,numint))
                    return false;
                connecb=true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if(key1 == "ROBOTS")
        {
            ss >> num;
            numint = stoi(num);
            if(rob==false&&reqb==false&&evenb==false)
            {
                if(!robotparser(file,numint))
                    return false;
                rob=true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if(key1 == "REQUESTS")
        {
            ss >> num;
            numint = stoi(num);
            if(reqb==false&&evenb==false)
            {
                if(!requestparser(file,numint))
                    return false;
                reqb=true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
        else if(key1 == "EVENTS")
        {
            ss >> num;
            numint = stoi(num);
            if(evenb==false)
            {
                if(!eventparser(file,numint))
                    return false;
                evenb=true;
            }
            else
            {
                orderissue(filename);
                return false;
            }
        }
    }
    return true;
}