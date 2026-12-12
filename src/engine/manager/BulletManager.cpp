#include "engine/manager/BulletManager.h"
#include "engine/manager/EffectManager.h"
#include "engine/batch/Batch.h"
#include "engine/ui/Frame.h"
#include "sdk/tools/Clock.h"

BulletManager::BulletManager(Application &app,std::vector<Bullet*> &bulletlist,BulletFactory &bulletfactory):
    app_(app),bulletlist_(bulletlist),bulletfactory_(bulletfactory)//,outline_(outline),player_(player)
{
    std::cout<<"build BulletManager"<<std::endl;
    bulletlist_.reserve(10000);
}

/*
void BulletManager::add_process(std::unique_ptr<Bullet> bullet)
{
    bulletlist_.emplace_back(std::move(bullet));
}
    */

void BulletManager::add_process(BulletConfig* bulletconfig,EffectConfig* effectconfig)
{
    bulletlist_.emplace_back(std::move(bulletfactory_.create(bulletconfig,effectconfig)));
    /*
    if(bulletconfig->bulletclass_==BulletClasses::LinearBullet)
    {
        bulletlist_.emplace_back(std::make_unique<LinearBullet>(bulletconfig->texture_,bulletconfig->spawn_point_,bulletconfig->target_point_,bulletconfig->v_,bulletconfig->r_));
    }
    if(bulletconfig->bulletclass_==BulletClasses::PlayerBullet)
    {
        bulletlist_.emplace_back(std::make_unique<PlayerBullet>(bulletconfig->texture_,bulletconfig->spawn_point_));
    }*/
}


void BulletManager::setResource(Resource* resource)
{
    resource_=resource;
}


void BulletManager::update()
{
    bulletlist_update();
}

void BulletManager::clear()
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        if((*it)->isDead())
        {
            bulletfactory_.destroy(*it);
            if((*it)->getBulletConfig()->shareconfig_.active_)
            {
                if(((*it)->getBulletConfig()->shareconfig_.batch_)!=nullptr)
                {
                    ((*it)->getBulletConfig()->shareconfig_.batch_)->decreace_bullet();
                }
            }
            (*it)->getBulletConfig()->shareconfig_.active_=false;//这里有一层保障，保证回收后子弹的shareconfig都是未启用状态
        }
    }

    bulletlist_.erase
    (
        std::remove_if
        (
            bulletlist_.begin(),bulletlist_.end(),
            [this](Bullet*& bullet)
            {
                if(bullet->isDead())
                {
                    //std::cout<<"dead"<<std::endl;
                    //std::cout<<bullet->getPosition().x<<" "<<bullet->getPosition().y<<std::endl;
                    return true;
                }
                else
                {
                    return false;
                }
            }
        ),
        bulletlist_.end()
    );
}

void BulletManager::clear_enemybullet()
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        if(!((*it)->isPlayer()))
        {
            (*it)->markDead();
            resource_->effectmanager_.add_process((*it)->getEffectConfig());
        }
    }
}

void BulletManager::clear_common_enemybullet()
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        if(!((*it)->isPlayer()))
        {
            if(!((*it)->isNotClear()))
            {
                (*it)->markDead();
                resource_->effectmanager_.add_process((*it)->getEffectConfig());
            }
        }
    }
}

void BulletManager::render(sf::RenderWindow& window)
{
    bulletlist_render(window);
}

void BulletManager::render(sf::RenderTexture& texture)
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        (*it)->drawtexture(texture);
    }
}

void BulletManager::render_mid(sf::RenderTexture& texture,int num)
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        (*it)->drawtexture_mid(texture,num);
    }
}

void BulletManager::bulletlist_update()
{
    /*
    playerbulletlist_clear();
    playerbulletlist_move();
    playerbulletlist_add();
    */
   for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
   {
        (*it)->update();
   }
}

void BulletManager::bulletlist_render(sf::RenderWindow& window)
{
    for(auto it=bulletlist_.begin();it!=bulletlist_.end();++it)
    {
        (*it)->drawwindow(window);
    }
}

/*
void BulletManager::playerbulletlist_clear()
{
    playerbulletlist_.erase
    (
        std::remove_if
        (
            playerbulletlist_.begin(),playerbulletlist_.end(),
            [this](const std::unique_ptr<Bullet>& bullet)
            {
                if((bullet->getPosition().x<outline_.getBounds_left())||(bullet->getPosition().y<-50)||(bullet->getPosition().x>outline_.getBounds_right())||(bullet->getPosition().y>outline_.getBounds_bottom()))
                {
                    return true;
                }
                else
                {
                    return false;
                }
            }
        ),
        playerbulletlist_.end()
    );
}
*/
/*
void BulletManager::playerbulletlist_move()
{
    for(auto it=playerbulletlist_.begin();it!=playerbulletlist_.end();++it)
    {
        (*it)->setPosition({(*it)->getPosition().x,(*it)->getPosition().y-12});
    }
}
*/