#include "engine/behaviors/behaviors/BreezyBlossom3.h"
#include "engine/core/Application.h"
#include "engine/manager/BulletManager.h"
#include "engine/mathematics/mathematics.h"
#include "engine/entities/Player.h"

BreezyBlossom3::BreezyBlossom3(Entity* entity,Resource* resource,YellowPage* yellowpage):
    entity_(entity),ShootBehavior(resource,yellowpage),shoot_clock_(24),bulletconfig_(resource->app_.bulletsheetTexture2_)
{
    shoot_clock_.reset();
    setBulletConfig();
}

void BreezyBlossom3::update()
{
    if(shoot_clock_.get_condition())
    {
        shoot_clock_.reset();

        sf::Vector2f direction=normalize(yellowpage_->player_->getPosition()-entity_->getPosition());
        direction=roundwithCenter({0,0},direction,getRandomNum(-10,10));
        sf::Vector2f spawnposition=entity_->getPosition();
        float v=getRandomNum(1.7,2);
        bulletconfig_.v_=v;
        bulletconfig_.spawn_point_=spawnposition;
        
        //std::cout<<spawnposition.x<<" "<<spawnposition.y<<std::endl;
        for(int i=1;i<=6;i++)
        {
            bulletconfig_.direction_=direction;
            resource_->bulletmanager_.add_process(&bulletconfig_,&effectconfig_);

            direction=roundwithCenter({0,0},direction,60);
        }
    }

    shoot_clock_.count();
}

void BreezyBlossom3::setBulletConfig()
{
    bulletconfig_.bulletclass_=BulletClasses::DirectBullet1;
    bulletconfig_.bulletsize_=BulletSize::Big;
    bulletconfig_.r_=13;
    bulletconfig_.bullet_index_={3,2};
}
