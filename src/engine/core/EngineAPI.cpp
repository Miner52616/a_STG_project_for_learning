#include "engine/core/EngineAPI.h"
#include "engine/manager/ScriptLoader.h"
#include "engine/manager/BulletManager.h"
#include "engine/manager/BatchManager.h"
#include "engine/batch/Batch.h"
#include "engine/packages/Resource.h"
#include "engine/packages/YellowPage.h"
#include "engine/entities/Entity.h"
#include "engine/dll_port/TranslateTool.h"
#include "engine/mathematics/mathematics.h"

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
    Resource* resource_ptr=reinterpret_cast<Resource*>(resource);
    BulletConfig bullet_config=BulletConfigTranslate(bulletconfig);
    EffectConfig effect_config=EffectConfigTranslate(effectconfig);
    resource_ptr->bulletmanager_.add_process(&bullet_config,&effect_config);
}

//后续完善了公共基类转引擎内部类再补上
void* createBatch(void* resource,EngineBatchConfig* batchconfig)
{
    Resource* resource_ptr=reinterpret_cast<Resource*>(resource);
    BatchConfig batch_config=BatchConfigTranslate(batchconfig);
    return resource_ptr->batchmanager_.add_process(&batch_config);
}

//后续完善了公共基类转引擎内部类再补上
void bundleBatch(void* batch,EngineBulletConfig* bulletconfig)
{
    Batch* batch_ptr=reinterpret_cast<Batch*>(batch);
    batch_ptr->bundle_config(bulletconfig);
}

//后续完善了资源注册后再补上
void* getAssetResource(void* resource,const char* name)
{
    Resource* resource_ptr=reinterpret_cast<Resource*>(resource);
    return reinterpret_cast<void*>(resource_ptr->app_.getRegisteredTexture(name));
}

float getRandomFloat(float min, float max)
{
    return getRandomNum(min, max);
}