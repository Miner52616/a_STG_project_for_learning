#pragma once
#include "phases/Phase.h"
#include <sol/sol.hpp>
#include "EngineSDK/ContentAPI.h"
#include "EngineSDK/EngineBehavior.h"

class LuaManager;
class Resource;
class YellowPage;
class MidPhase;
class SpellPhase;
class Enemy;
class Boss;
class Entity;
class Behavior;


using BehaviorCreator=std::function<std::unique_ptr<Behavior>(Entity*,const sol::table&)>;

/*
using BehaviorRawCreator=Behavior*(*)(Entity*,const sol::table&);
using BehaviorDestory=void(*)(Behavior*);

struct BehaviorDeleter
{
    BehaviorDestory destory_;

    void operator()(Behavior* behavior)
    {
        if(behavior)
        {
            destory_(behavior);
        }
    }
};
*/

class BFactory
{
private:
    Resource* resource_;
    YellowPage* yellowpage_;
    EngineRunTimeAPI engine_api_;

public:
    //using BehaviorCreator=std::function<std::unique_ptr<Behavior>(Entity*,const sol::table&)>;
private:
    std::unordered_map<std::string,BehaviorCreator> behaviorregistry_;
    std::unordered_map<std::string,BehaviorRawCreator> behaviorrawregistry_;
    std::unordered_map<std::string,BehaviorDestory> behaviordestoryregistry_;
public:
    BFactory();
    void registerBehavior(const std::string& name,BehaviorCreator creator);
    void registerBehavior(const std::string& name,BehaviorRawCreator creator,BehaviorDestory destory);
    void setResource(Resource* resource);
    void setYellowPage(YellowPage* yellowpage);
    std::unique_ptr<Behavior> buildBehavior(Entity* enemy,const sol::table& behaviorscript);
    std::unique_ptr<EngineBehavior,EngineBehaviorDeleter> buildDLLBehavior(Entity* enemy,const sol::table& behaviorscript);
}; 

class SFactory
{
private:
    Resource* resource_;
    YellowPage* yellowpage_;
    BFactory Bfactory_;

public:
    void setResource(Resource* resource);
    void setYellowPage(YellowPage* yellowpage);
    std::unique_ptr<SpellPhase> buildSpell(Boss* boss,const sol::table& enemyscript);
    void registerBehavior(const std::string& name,BehaviorRawCreator creator,BehaviorDestory destory);
};

class EFactory
{
private:
    Resource* resource_;
    YellowPage* yellowpage_;
    BFactory Bfactory_;

public:
    void setResource(Resource* resource);
    void setYellowPage(YellowPage* yellowpage);
    std::unique_ptr<Enemy> buildEnemy(const sol::table& spellscript);
    void registerBehavior(const std::string& name,BehaviorRawCreator creator,BehaviorDestory destory);
};

class PFactory
{
private:
    Resource* resource_;
    YellowPage* yellowpage_;
    EFactory Efactory_;
    SFactory Sfactory_;

public:
    using PhaseCreator=std::function<std::unique_ptr<Phase>(const sol::table& phasescript)>;
private:
    std::unordered_map<std::string,PhaseCreator> phaseregistry_;
public:
    PFactory();
    void registerPhase(const std::string& name,PhaseCreator creator);
    void setResource(Resource* resource);
    void setYellowPage(YellowPage* yellowpage);
    std::unique_ptr<Phase> buildPhase(const sol::table& phasescript);
    void registerBehavior(const std::string& name,BehaviorRawCreator creator,BehaviorDestory destory);
};

class ScriptLoader
{
private:
    LuaManager& lua_;
    Resource* resource_;
    YellowPage* yellowpage_;
    PFactory Pfactory_;

public:
    ScriptLoader(LuaManager& lua);
    void setResource(Resource* resource);
    void setYellowPage(YellowPage* yellowpage);
    void loadPhase(const std::string& path);
    void registerBehavior(const std::string& name,BehaviorRawCreator creator,BehaviorDestory destory);
}; 