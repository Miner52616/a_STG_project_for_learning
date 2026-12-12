#pragma once
#include "engine/phases/Phase.h"

class EnemyManager;

class TimePhase:public Phase
{
protected:
    int frame_;
    int target_frame_;
    
public:
    TimePhase(Resource* resource,YellowPage* yellowpage,int target_frame);

protected:
    void frame_forward();
    bool isTimeup() const;
};