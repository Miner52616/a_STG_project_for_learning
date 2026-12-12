#pragma once
#include "sdk/ContentAPI.h"
#include "sdk/EngineEffectConfig.h"

class EngineBehavior
{
protected:
    EngineResource resource_;
    EngineRunTimeAPI api_;
    EngineEffectConfig effectconfig_;

protected:
    virtual void setEffectConfig();
public:
    EngineBehavior(EngineResource resource,EngineRunTimeAPI api);
    virtual ~EngineBehavior(){;};
    //void setResource(void* resource);
    //void setYellowPage(void* yellowpage);
    //void setEntity(void* entity);
    virtual void update()=0;
};

class EngineBehaviorDeleter
{
public:
    BehaviorDestory destory_;

    void operator()(EngineBehavior* behavior)
    {
        if(behavior)
        {
            destory_(behavior);
        }
    }
};