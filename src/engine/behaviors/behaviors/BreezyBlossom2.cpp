#include "engine/behaviors/behaviors/BreezyBlossom2.h"
#include "engine/core/Application.h"
#include "engine/manager/BulletManager.h"
#include "engine/mathematics/mathematics.h"
#include "engine/entities/Player.h"

BreezyBlossom2::BreezyBlossom2(Entity* entity,Resource* resource,YellowPage* yellowpage):
    entity_(entity),ShootBehavior(resource,yellowpage),shoot_clock_(6),bulletconfig_(resource->app_.bulletsheetTexture_)
{
    shoot_clock_.reset();
    setBulletConfig();
}

void BreezyBlossom2::update()
{
    if(shoot_clock_.get_condition())
    {
        shoot_clock_.reset();

        sf::Vector2f direction=roundwithCenter({0,0},{0,1},getRandomNum(-10,10));
        sf::Vector2f spawnposition={getRandomNum(10,760),15};
        float v=getRandomNum(4,7);
        bulletconfig_.v_=v;
        bulletconfig_.direction_=direction;
        bulletconfig_.angle_=RadTransToDegree(atan2f(direction.y,direction.x))+90;
        bulletconfig_.spawn_point_=spawnposition;

        resource_->bulletmanager_.add_process(&bulletconfig_,&effectconfig_);
    }

    shoot_clock_.count();
}

void BreezyBlossom2::setBulletConfig()
{
    bulletconfig_.bulletclass_=BulletClasses::DirectBullet1;
    bulletconfig_.bulletbehavior_=BulletBehavior::Direct;
    bulletconfig_.r_=5;
    bulletconfig_.bullet_index_={5,3};
}
