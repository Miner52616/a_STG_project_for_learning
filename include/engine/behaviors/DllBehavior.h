#pragma once
#include "engine/behaviors/ShootBehavior.h"
#include "sdk/EngineBehavior.h"

class DllBehavior:public ShootBehavior
{
protected:
    std::unique_ptr<EngineBehavior,EngineBehaviorDeleter> enginebehavior_=nullptr;

public:
    DllBehavior(Resource* resource,YellowPage* yellowpage);
    void setBulletConfig() override {;};
    void update() override;
    void setBehavior(std::unique_ptr<EngineBehavior,EngineBehaviorDeleter> enginebehavior);
};
