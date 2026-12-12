#pragma once
#include <memory>
#include <vector>
#include <queue>
#include "engine/entities/Bullet.h"
#include "engine/bullets/LinearBullet.h"
#include "engine/bullets/PlayerBullet.h"
#include "engine/packages/BulletConfig.h"
#include "engine/packages/Resource.h"
#include "engine/packages/YellowPage.h"

class BulletFactory
{
    
private:
    Application& app_;
    Resource* resource_;
    YellowPage* yellowpage_;

    int poolsize_=8000;
    std::vector<Bullet> bulletlist_;
    std::vector<int> free_list_;

    void initialize(int size);


public:
    BulletFactory(Application& app);
    void setResource(Resource* resource);
    void setYellowPage(YellowPage* yellowpage);
    int getPoolSize();

    Bullet* create(BulletConfig* bulletconfig,EffectConfig* effectconfig);

    void destroy(Bullet* bullet);
    Bullet* getBullet();
};

//void copyconfig(BulletConfig* copy,BulletConfig* origin);