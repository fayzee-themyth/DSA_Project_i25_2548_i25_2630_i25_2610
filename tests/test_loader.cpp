#include <iostream>
#include "loader.h"
#include "type.h"
using namespace std;

int main(int argc, char** argv)
{
    if(argc < 2)
    {
        cout<<"usage: test_loader <scenario file>"<<endl;
        return 1;
    }
    if(!loadScenario(argv[1]))
    {
        cout<<"LOAD FAILED"<<endl;
        return 1;
    }
    cout<<"locations "<<locvec.size()<<endl;
    cout<<"connections "<<convec.size()<<endl;
    cout<<"robots "<<robvec.size()<<endl;
    cout<<"requests "<<reqvec.size()<<endl;
    cout<<"events "<<Eventvec.size()<<endl;
    cout<<"max_steps "<<max_steps<<" speed "<<speed<<endl;
    return 0;
}