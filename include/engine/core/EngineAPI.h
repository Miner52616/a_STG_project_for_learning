#pragma once
#include "sdk/EngineMathematics.h"
#include "sdk/ContentAPI.h"

void registerBehavior(void* scriptloader,const char* name,BehaviorRawCreator creator,BehaviorDestory destory);

//仅传递句柄或传递SDK公共基类
Vector2f getPlayerPosition(void* yellopage);
Vector2f getPosition(void* entity);
void createBullet(void* resource,EngineBulletConfig* bulletconfig,EngineEffectConfig* effectconfig);
void* createBatch(void* resource,EngineBatchConfig* batchconfig);
void bundleBatch(void* batch,EngineBulletConfig* bulletconfig);
void* getAssetResource(void* resource,const char* name);
float getRandomFloat(float min, float max);