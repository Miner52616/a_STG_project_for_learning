#pragma once
#include "engine/behaviors/Behavior.h"

class Entity;

class MoveToRandom1:public Behavior
{
private:
    Entity* entity_;
    sf::Vector2f nextposition_;
    Clock clock2_;

public:
    MoveToRandom1(Entity* entity);
    MoveToRandom1();
    MoveToRandom1(Resource* resource,YellowPage* yellowpage);
    void update() override;
    void set_entity(Entity* entity);
    void set_start(int start);
};