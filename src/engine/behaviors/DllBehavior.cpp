#include "engine/behaviors/DllBehavior.h"

DllBehavior::DllBehavior(Resource* resource,YellowPage* yellowpage):
    ShootBehavior(resource,yellowpage)
{
    ;
}

void DllBehavior::update()
{
    enginebehavior_->update();
}

void DllBehavior::setBehavior(std::unique_ptr<EngineBehavior,EngineBehaviorDeleter> enginebehavior)
{
    enginebehavior_=std::move(enginebehavior);
}