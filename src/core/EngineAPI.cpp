#include "core/EngineAPI.h"
#include "manager/ScriptLoader.h"
#include "manager/BulletManager.h"
#include "manager/BatchManager.h"
#include "batch/Batch.h"
#include "packages/Resource.h"
#include "packages/YellowPage.h"
#include "entities/Entity.h"

class BulletConfig;
class EffectConfig;
class BatchConfig;

void registerBehavior(void* scriptloader,const char* name,BehaviorRawCreator creator,BehaviorDestory destory)
{
    ScriptLoader* loader=reinterpret_cast<ScriptLoader*>(scriptloader);
    loader->registerBehavior(name,creator,destory);
}

Vector2f getPlayerPosition(void* yellowpage)
{
    YellowPage* yellowpage_ptr=reinterpret_cast<YellowPage*>(yellowpage);
    sf::Vector2f raw_position=yellowpage_ptr->player_->getPosition();
    Vector2f position(raw_position.x,raw_position.y);
    return position;
}

Vector2f getPosition(void* entity)
{
    Entity* entity_ptr=reinterpret_cast<Entity*>(entity);
    sf::Vector2f raw_position=entity_ptr->getPosition();
    Vector2f position(raw_position.x,raw_position.y);
    return position;
}

//后续完善了公共基类转引擎内部类再补上
void createBullet(void* resource,EngineBulletConfig* bulletconfig,EngineEffectConfig* effectconfig)
{
    ;
}

//后续完善了公共基类转引擎内部类再补上
void* createBatch(void* resource,EngineBatchConfig* batchconfig)
{
    return nullptr;
}

//后续完善了公共基类转引擎内部类再补上
void bundleBatch(void* batch,EngineBulletConfig* bulletconfig)
{
    ;
}

//后续完善了资源注册后再补上
void* getAssetResource(void* resource,const char* name)
{
    return nullptr;
}