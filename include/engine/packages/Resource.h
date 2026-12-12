#pragma once
#include <memory>
#include "engine/packages/YellowPage.h"

class AssetsResource;
class BulletManager;
class DropManager;
class BombManager;
class EffectManager;
class BatchManager;
class CollisionSystem;
class PhaseController;
class Player;
class NumLine1;
class Debug;
class Keys;

class Resource
{
public:
    Resource(AssetsResource &app,Debug &debug,BulletManager &bulletmanager,DropManager &dropmanager,BombManager &bombmanager,EffectManager &effectmanager,BatchManager& batchmanager,CollisionSystem &collisionsystem,PhaseController &phasecontroller,Keys &keys);
    AssetsResource &app_;
    Debug &debug_;
    BulletManager &bulletmanager_;
    DropManager &dropmanager_;
    BombManager &bombmanager_;
    EffectManager &effectmanager_;
    BatchManager &batchmanager_;
    CollisionSystem &collisionsystem_;
    PhaseController &phasecontroller_;
    Keys &keys_;
    //Player* player_;
    //YellowPage yellowpage_;
    //NumLine1 &high_score_line_;
    //NumLine1 &score_line_;

public:
    //void setPlayer(Player* player);
};