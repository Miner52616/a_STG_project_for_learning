#include "engine/phases/basicphases/TimePhase.h"
#include "engine/manager/PhaseController.h"
#include "engine/manager/EnemyManager.h"
#include "engine/manager/BulletManager.h"

TimePhase::TimePhase(Resource* resource,YellowPage* yellowpage,int target_frame):
    Phase(resource,yellowpage),frame_(0),target_frame_(target_frame)
{
    ;
}

void TimePhase::frame_forward()
{
    frame_++;
}

bool TimePhase::isTimeup() const
{
    if(frame_>=target_frame_)
    {
        return true;
    }
    else
    {
        return false;
    }
}
/*
void TimePhase::update()
{
    
    enemymanager_.update(frame_);
    bulletmanager_.update();
    frame_++;

    if(frame_>=target_frame_)
    {
        enemymanager_.clear();
        change_=true;
    }
        

    if(frame_>=target_frame_)
    {
        enemymanager_.clear();
        phasecontroller_.phase_change();
    }
}

void TimePhase::render(sf::RenderWindow& window)
{
    enemymanager_.render(window);
    bulletmanager_.render(window);
}
    */