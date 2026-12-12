#pragma once
#include "engine/entities/Bomb.h"
#include "engine/behaviors/behaviors/RoundMove1.h"
#include "engine/behaviors/behaviors/AimMove2.h"
#include "engine/packages/YellowPage.h"
#include "engine/packages/EffectConfig.h"
#include "sdk/tools/Clock.h"

class LeiTan:public Bomb
{
private:
    Resource* resource_;
    YellowPage* yellowpage_;

    int phase_=1;
    
    std::unique_ptr<RoundMove1> roundmove1_;
    std::unique_ptr<AimMove2> aimmove2_;

    Clock clock_;
    float damage1_=8;
    float damage2_=1;

    std::unique_ptr<EffectConfig> effectconfig_;

public:
    LeiTan(const sf::Texture &texture,sf::Vector2f position,YellowPage* yellowpage,Resource* resource);
    LeiTan(const sf::Texture &texture,sf::Vector2f position,float damage,YellowPage* yellowpage,Resource* resource);
    LeiTan(const sf::Texture &texture,sf::Vector2f position,sf::Vector2f direction,float damage1,float damage2,float v,YellowPage* yellowpage,Resource* resource);

private:

public:
    void update() override;
    void phase_change();
    int getPhase() override;
    float getDamage() override;
};