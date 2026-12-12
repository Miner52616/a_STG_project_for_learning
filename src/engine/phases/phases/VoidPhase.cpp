#include "engine/phases/phases/VoidPhase.h"
#include "engine/core/Application.h"
#include "engine/manager/EnemyManager.h"
#include "engine/manager/BulletManager.h"
#include "engine/manager/PhaseController.h"
#include "engine/manager/CollisionSystem.h"
#include "engine/entities/Player.h"
#include "engine/mathematics/mathematics.h"
#include "engine/behaviors/behaviors/AimMove2.h"

VoidPhase::VoidPhase(Resource* resource,YellowPage* yellowpage,int target_frame):
    TimePhase(resource,yellowpage,target_frame)
{
    ;
}

void VoidPhase::update()
{
    frame_forward();

    if(isTimeup())
    {
        change_=true;
    }
}

void VoidPhase::render(sf::RenderWindow& window)
{
    ;
}

void VoidPhase::render(sf::RenderTexture& texture)
{
    ;
}

void VoidPhase::render_mid(sf::RenderTexture& texture,int num)
{
    ;
}

void VoidPhase::be_damage(float damage)
{
    ;
}

void VoidPhase::ProcessCollision()
{
    ;
}

sf::Vector2f VoidPhase::get_targetposition_for_LeiTan(AimMove2* move)
{
    move->set_aimstate(AimState::LOCKED);
    return get_randomposition_for_LeiTan(move->get_v());
}

sf::Vector2f VoidPhase::get_closest_target(sf::Vector2f position)
{
    //{2500,2500}是默认值，接收到这个时按无索敌对象处理
    return {2500,2500};
}