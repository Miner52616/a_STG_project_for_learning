#include "engine/manager/CollisionSystem.h"
#include "engine/manager/EffectManager.h"
#include "engine/collision/CollisionCheck.h"
#include "engine/entities/Entity.h"
#include "engine/entities/Boss.h"
#include "engine/entities/Enemy.h"
#include "engine/entities/Player.h"
#include "engine/entities/Bullet.h"
#include "engine/entities/Drop.h"
#include "engine/entities/Bomb.h"
#include "engine/ui/NumLine1.h"
#include "engine/mathematics/mathematics.h"

CollisionSystem::CollisionSystem(std::vector<Bullet*> &bulletlist,std::vector<std::unique_ptr<Drop>> &droplist,std::vector<std::unique_ptr<Bomb>> &bomblist):
    bulletlist_(bulletlist),droplist_(droplist),bomblist_(bomblist)
{
    std::cout<<"build CollisionSystem"<<std::endl;
}

void CollisionSystem::set_resource(Resource* resource)
{
    resource_=resource;
}

void CollisionSystem::set_yellowpage(YellowPage* yellowpage)
{
    yellowpage_=yellowpage;
}

void CollisionSystem::HandleCollision(Boss* boss,Bullet *bullet)
{
    if(bullet->isPlayer())
    {
        if(isCollisionSimple(*boss,*bullet))
        {
            if(isCollision(*boss,*bullet))
            {
                //std::cout<<"boss collision"<<std::endl;
                bullet->markDead();
                resource_->effectmanager_.add_process(bullet->getEffectConfig());
                boss->be_damage(bullet->getDamage());
            }
        }
    }
}

void CollisionSystem::HandleCollision(Enemy* enemy,Bullet *bullet)
{
    if((bullet->isPlayer())&&(enemy->isExist()))
    {
        if(isCollisionSimple(*enemy,*bullet))
        {
            if(isCollision(*enemy,*bullet))
            {
                //std::cout<<"enemy collision"<<std::endl;
                bullet->markDead();
                resource_->effectmanager_.add_process(bullet->getEffectConfig());
                enemy->be_damage(bullet->getDamage());
            }
        }
    }
}

void CollisionSystem::HandleCollision(Player* player,Bullet *bullet)
{
    if(!bullet->isPlayer())
    {
        if(isCollisionSimple(*player,*bullet))
        {
            if(isCollision(*player,*bullet))
            {
                //std::cout<<"player collision"<<std::endl;
                bullet->markDead();
                resource_->effectmanager_.add_process(bullet->getEffectConfig());
                player->be_damage();
                player->setMissed(true);
            }
            if(isGraze(*player,*bullet)&&(!bullet->isGrazed()))
            {
                bullet->markGrazed();
                yellowpage_->graze_line_.setCurrentNum(yellowpage_->graze_line_.getCurrentNum()+1);
            }
        }
    }
}

void CollisionSystem::HandleCollision(Player* player,Drop *drop)
{
    if(isCollisionSimple(*player,*drop))
    {
        if(isCollision(*player,*drop))
        {
            drop->markDead();
            drop->score();
            /*
            int score=0;
            switch (drop->getType())
            {
            case DropType::Score:
                //score=the_min(500,750*((900-drop->getPosition().y)/900))+500;
                //yellowpage_->score_line_.setCurrentNum(yellowpage_->score_line_.getCurrentNum()+score);
                break;
        
            case DropType::Power:
                //score=5;
                //yellowpage_->power_line_.setCurrentNum(yellowpage_->power_line_.getCurrentNum()+score);
                break;

            default:
                break;
            }

            drop->setScore(score);
            */
        }
    }
}

void CollisionSystem::HandleBeGet(Player* player,Drop *drop)
{
    if(!drop->isGot())
    {
        if(isGetSimple(*player,*drop))
        {
            if(isGet(*player,*drop))
            {
                drop->setPhase(2);
            }
        }
    }
}

void CollisionSystem::HandleCollision(Bomb* bomb,Bullet *bullet)
{
    if(!bullet->isPlayer())
    {
        if(isCollisionSimple(*bomb,*bullet))
        {
            if(isCollision(*bomb,*bullet))
            {
                //std::cout<<"bomb collision"<<std::endl;
                if(!(bullet->isNotClear()))
                bullet->markDead();
                resource_->effectmanager_.add_process(bullet->getEffectConfig());
            }
        }
    }
}

void CollisionSystem::HandleCollision(Enemy* enemy,Bomb* bomb)
{
    if(enemy->isExist())
    {
        if(isCollisionSimple(*enemy,*bomb))
        {
            if(isCollision(*enemy,*bomb))
            {
                    switch (bomb->getPhase())
                {
                case 1:
                    enemy->be_damage(bomb->getDamage());
                    break;

                case 2:
                    enemy->be_damage(bomb->getDamage());
                    bomb->phase_change();
                    break;

                case 3:
                    enemy->be_damage(bomb->getDamage());
                    break;

                default:
                    break;
                }
            }
        }
        
        if(bomb->getPhase()==4)
        {
            if(isBomb(*enemy,*bomb))
            {
                enemy->be_damage(bomb->getDamage());
            }
            bomb->phase_change();
        }
    }
}

void CollisionSystem::HandleCollision(Boss* boss,Bomb* bomb)
{
    if(isCollisionSimple(*boss,*bomb))
    {
        if(isCollision(*boss,*bomb))
        {
            switch (bomb->getPhase())
            {
            case 1:
                boss->be_damage(bomb->getDamage());
                break;

            case 2:
                boss->be_damage(bomb->getDamage());
                bomb->phase_change();
                break;

            case 3:
                boss->be_damage(bomb->getDamage());
                break;

            case 4:
                boss->be_damage(bomb->getDamage());
                bomb->phase_change();

            default:
                break;
            }
        }
    }
}

void CollisionSystem::ProcessCollision(Boss* boss)
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        HandleCollision(boss,*it);
    }
    for(auto it=bomblist_.begin();it!=bomblist_.end();++it)
    {
        HandleCollision(boss,it->get());
    }
}

void CollisionSystem::ProcessCollision(Enemy* enemy)
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        HandleCollision(enemy,*it);
    }
    for(auto it=bomblist_.begin();it!=bomblist_.end();++it)
    {
        HandleCollision(enemy,it->get());
    }
}

void CollisionSystem::ProcessCollision(Player* player)
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        HandleCollision(player,*it);
    }
    for(auto it=droplist_.begin();it!=droplist_.end();++it)
    {
        HandleCollision(player,it->get());
        HandleBeGet(player,it->get());
    }
}

void CollisionSystem::ProcessCollision(Bomb* bomb)
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        HandleCollision(bomb,*it);
    }
}