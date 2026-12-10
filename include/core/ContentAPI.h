#pragma once
#include "EngineSDK/EngineMathematics.h"
#include "EngineSDK/EngineBulletConfig.h"
#include "EngineSDK/EngineEffectConfig.h"
#include "EngineSDK/EngineBatchConfig.h"
#include "sol/sol.hpp"

class EngineBehavior;
class EngineBulletConfig;
class EngineEffectConfig;
class EngineBatchConfig;//BatchConfig由于没有STL对象，直接作为SDK基类使用
struct EngineRegisterAPI;
struct EngineResource;
struct EngineRunTimeAPI;
using BehaviorRawCreator=EngineBehavior*(*)(EngineResource resource,EngineRunTimeAPI api,const sol::table& table);
using BehaviorDestory=void(*)(EngineBehavior* behavior);

struct EngineRegisterAPI
{
    //接口依赖注入时使用
    void* scriptloader_=nullptr;
    void (*registerBehavior_)(void* scriptloader,const char* name,BehaviorRawCreator creator,BehaviorDestory destory)=nullptr;
};

struct EngineResource
{
    void* entity_=nullptr;
    void* resource_=nullptr;
    void* yellopage_=nullptr;
};

struct EngineRunTimeAPI
{
    //对象依赖注入时使用
    //只依赖公共基类。引擎内部类的资源全部只传递句柄
    Vector2f (*getPlayerPosition)(void* yellopage);
    Vector2f (*getPosition)(void* entity);
    void (*createBullet)(void* resource,EngineBulletConfig* bulletconfig,EngineEffectConfig* effectconfig);
    void* (*createBatch)(void* resource,EngineBatchConfig* batchconfig);
    void (*bundleBatch)(void* batch,EngineBulletConfig* bulletconfig);
    void* (*getAssetResource)(void* resource,const char* name);//后续改为采用将各个Texture注册，与不同字符串关联，使用字符串来获取Texture的方式
};

struct ContentAPI
{
    void (*registerBehavior)(const EngineRegisterAPI* engineAPI);
};

extern "C"
{
    __declspec(dllexport)
    const ContentAPI* getContentAPI();
}