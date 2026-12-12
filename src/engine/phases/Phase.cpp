#include "engine/phases/Phase.h"
#include "engine/core/Application.h"
#include "engine/manager/PhaseController.h"
#include "engine/manager/BulletManager.h"
#include "engine/manager/CollisionSystem.h"

Phase::Phase(Resource* resource,YellowPage* yellowpage):
    resource_(resource),yellowpage_(yellowpage),change_(false)
{
    ;
}

bool Phase::isFinish()
{
    return change_;
}



/*
void Phase::phase_change()
{
    phasecontroller_.phase_change();
}
    */