#pragma once
#include "engine/core/Application.h"
#include "engine/entities/Player.h"
#include "engine/entities/Bullet.h"
#include "engine/bullets/LinearBullet.h"
#include "engine/bullets/PlayerBullet.h"
#include "engine/packages/BulletConfig.h"
#include "engine/manager/BulletFactory.h"

class BulletManager
{
private:
    Application &app_;
    std::vector<Bullet*> &bulletlist_;
    BulletFactory &bulletfactory_;
    Resource* resource_;

public:
    BulletManager(Application &app,std::vector<Bullet*> &bulletlist,BulletFactory &bulletfactory);
    //void add_process(std::unique_ptr<Bullet> bullet);
    void add_process(BulletConfig* bulletconfig,EffectConfig* effectconfig);
    void setResource(Resource* resource);
    void update();
    void clear();
    void clear_enemybullet();
    void clear_common_enemybullet();
    void render(sf::RenderWindow& window);
    void render(sf::RenderTexture& texture);
    void render_mid(sf::RenderTexture& texture,int num);

private:
    void bulletlist_update();
    void bulletlist_render(sf::RenderWindow& window);
};