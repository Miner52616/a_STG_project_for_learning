#include "engine/behaviors/behaviors/AimMove1.h"
#include "engine/entities/Entity.h"
#include "engine/entities/Player.h"

AimMove1::AimMove1(std::shared_ptr<Entity> entity):
    entity_(entity),v_(20)
{
    ;
}

AimMove1::AimMove1():
    v_(20)
{
    ;
}

AimMove1::AimMove1(Resource* resource,YellowPage* yellowpage):
    Behavior(resource,yellowpage),v_(20)
{
    ;
}

void AimMove1::update()
{
    entity_->store_position();
    entity_->setPosition(entity_->getPosition()+v_*((yellowpage_->player_->getPosition()-entity_->getPosition())/((yellowpage_->player_->getPosition()-entity_->getPosition()).length())));
}

void AimMove1::set_entity(std::shared_ptr<Entity> entity)
{
    entity_=entity;
}

void AimMove1::set_v(int v)
{
    v_=v;
}