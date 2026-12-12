#pragma once
#include "engine/entities/Entity.h"
#include "engine/phases/Phase.h"
#include "engine/manager/PhaseController.h"

class BulletManager;

class Boss:public Entity
{
protected:
    //BulletManager &bulletmanager_;//只是用于申请发射子弹
    Resource* resource_;

    std::vector<std::unique_ptr<Phase>> phaselist_;//只管怎么更新boss（移动与发弹），无需维护子弹
    PhaseController phasecontroller_;

    bool beaten_;

public:
    Boss(const sf::Texture &texture,Resource* resource);
    virtual void update();
    virtual void render(sf::RenderWindow& window);
    virtual void render(sf::RenderTexture& texture);
    virtual void render_mid(sf::RenderTexture& texture,int num);
    void add_phase(std::unique_ptr<Phase> spellphase);
    PhaseController* getPhaseController();
    void be_damage(float damage);
    void ProcessCollision();
    bool isBeaten();
    bool isDead() const override;//判断符卡是否结束，给掉落行为使用的
};