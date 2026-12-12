#pragma once
#include "engine/packages/Resource.h"
#include "engine/packages/YellowPage.h"
#include <SFML/Graphics.hpp>

class Application;
class PhaseController;
class BulletManager;
class CollisionSystem;
class AimMove2;

class Phase
{
protected:
    //Application &app_;
    //BulletManager &bulletmanager_;
    //CollisionSystem &collisionsystem_;
    Resource* resource_;
    YellowPage* yellowpage_;

    bool change_;

public:
    Phase(Resource* resource,YellowPage* yellowpage);
    virtual void update()=0;
    virtual void render(sf::RenderWindow& window)=0;
    virtual void render(sf::RenderTexture& texture)=0;
    virtual void render_mid(sf::RenderTexture& texture,int num)=0;
    bool isFinish();
    virtual void be_damage(float damage)=0;
    virtual void ProcessCollision()=0;
    virtual sf::Vector2f get_targetposition_for_LeiTan(AimMove2* move)=0;
    virtual sf::Vector2f get_closest_target(sf::Vector2f position)=0;
protected:
//    virtual void phase_change();
};