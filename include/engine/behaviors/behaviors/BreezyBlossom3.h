#pragma once
#include "engine/behaviors/ShootBehavior.h"
#include "engine/packages/BulletConfig.h"
#include "sdk/tools/Clock.h"

class Entity;

class BreezyBlossom3:public ShootBehavior
{
private:
    Entity* entity_;
    BulletConfig bulletconfig_;

    Clock shoot_clock_;

public:
    BreezyBlossom3(Entity* entity,Resource* resource,YellowPage* yellowpage);
    void update() override;
    void setBulletConfig();
};