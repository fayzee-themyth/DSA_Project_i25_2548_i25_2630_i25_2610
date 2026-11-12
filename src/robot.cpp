#include "robot.h"

Robot::Robot(int id,int st_loc,int batt,int max, int cat_num,int cap_num, bool Aval, bool Trav, bool Perf, bool Ret, bool Rec)
{
    this->id=id;
    this->start_location=st_loc;
    this->current_location=start_location;
    this->battery_level=batt;
    this->max_level=max;
    this->cat=(Category)cat_num;
    this->cap=(Capability)cap_num;
    this->Available=Aval;
    this->Travelling=Trav;
    this->Performing=Perf;
    this->Returning=Ret;
    this->Recharging=Rec;
    
}
    int Robot::getID()
    {
        return id;
    }
    int Robot::getbatterlevel()
    {
        return this->battery_level;
    }
    Category Robot::getCat()
    {
        return this->cat;
    }
    Capability Robot::getCap()
    {
        return this->cap;
    }
    int Robot::getMaxBattery()
    {
        return max_level;
    }
    int Robot::getLocation()
    {
        return this->current_location;
    }
    bool Robot::canAfford(int b)
    {
        if(b>this->battery_level)
            return false;
        return true;
    }
    bool Robot::isAvailable()
    {
        return this->Available;
    }
    bool Robot::canServe(Category c1)
    {
        if(c1==(Category)1)
            return true;
        if(cap==CAP_GENERAL) return true;
        else if(int(c1)==int(cat)) return true;
        return false;
        }
    void Robot::drainBattery(int a)
    {
        int drainage=(a>this->battery_level)?this->battery_level:a;        this->battery_level-=drainage;
    }
    void Robot::recharge(int a)
    {
        int new1=this->battery_level+a;
        this->battery_level=(new1>max_level)?max_level:new1;
    }
    bool Robot::state (int a)
    {
        switch ((a))
        {
        case 1:
            if(this->Recharging||this->Returning||this->Performing||this->Travelling)
            {
                this->Available=true;
                this->Recharging=false;
                this->Returning=false;
                this->Travelling=false;
                this->Performing=false;
                return true;
            }
            return false;
            break;
        case 2:
            if(this->Available)
            {
                this->Available=false;
                this->Recharging=false;
                this->Returning=false;
                this->Travelling=true;
                this->Performing=false;
                return true;
            }
            return false;
            break;
        case 3:
            if(this->Travelling)
            {
                this->Available=false;
                this->Recharging=false;
                this->Returning=false;
                this->Travelling=false;
                this->Performing=true;
                return true;
            }
            return false;
            break;
        case 4:
            if(this->Performing)
            {
                this->Available=false;
                this->Recharging=false;
                this->Returning=true;
                this->Travelling=false;
                this->Performing=false;
                return true;
            }
            return false;
            break;
        case 5:
            if(this->Available||this->Returning)
            {
                this->Available=false;
                this->Recharging=true;
                this->Returning=false;
                this->Travelling=false;
                this->Performing=false;
                return true;
            }
            return false;
            break;
        
        default:
        cout<<"Wrong Input maybe!!"<<endl;
            return false;
        }

    }