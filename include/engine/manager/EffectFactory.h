#pragma once
#include <memory>
#include <vector>
#include "engine/packages/EffectConfig.h"

class Effect;
class Overlay;
class Application;

class EffectFactory
{
private:
    Application& app_;

    int poolsize_=8000;
    std::vector<Effect> effectlist_;
    std::vector<int> free_list_;

    void initialize(int size);
    Effect* getEffect();

public:
    EffectFactory(Application& app);
    std::unique_ptr<Overlay> create(OverlayConfig* overlayconfig);
    //std::unique_ptr<Effect> create(EffectConfig* effectconfig);
    Effect* create(EffectConfig* effectconfig);
    void destroy(Effect* effect);
};

//void copyconfig(EffectConfig* copy,EffectConfig* origin);