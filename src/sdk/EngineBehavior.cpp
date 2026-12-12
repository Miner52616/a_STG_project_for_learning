#include "sdk/EngineBehavior.h"

EngineBehavior::EngineBehavior(EngineResource resource,EngineRunTimeAPI api):
    resource_(resource),api_(api)
{
    setEffectConfig();
}

void EngineBehavior::setEffectConfig()
{
    effectconfig_.effect_index_={1,1};
    effectconfig_.effecttype_=EngineEffectType::Bullet_Air;
    effectconfig_.random_rotate_=true;
    effectconfig_.texturelist_size_=8;
    effectconfig_.current_texture_num_=0;
    effectconfig_.time_=32;
}

/*
void EngineBehavior::setResource(void* resource)
{
    resource_.resource_=resource;
}

void EngineBehavior::setYellowPage(void* yellowpage)
{
    resource_.yellopage_=yellowpage;
}

void EngineBehavior::setEntity(void* entity)
{
    resource_.entity_=entity;
}
    */