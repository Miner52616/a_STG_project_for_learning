#include "engine/dll_port/TranslateTool.h"

sf::Vector2f VectorTranslate(Vector2f vector)
{
    return sf::Vector2f(vector.x_,vector.y_);
}

sf::Vector2i VectorTranslate(Vector2i vector)
{
    return sf::Vector2i(vector.x_,vector.y_);
}

BulletConfig BulletConfigTranslate(EngineBulletConfig enginebulletconfig)
{
    return BulletConfig(enginebulletconfig);
}

BulletConfig BulletConfigTranslate(EngineBulletConfig* enginebulletconfig)
{
    return BulletConfig(*enginebulletconfig);
}

EffectConfig EffectConfigTranslate(EngineEffectConfig engineeffectconfig)
{
    return EffectConfig(engineeffectconfig);
}

EffectConfig EffectConfigTranslate(EngineEffectConfig* engineeffectconfig)
{
    return EffectConfig(*engineeffectconfig);
}

BatchConfig BatchConfigTranslate(EngineBatchConfig batchconfig)
{
    return BatchConfig(batchconfig);
}

BatchConfig BatchConfigTranslate(EngineBatchConfig* batchconfig)
{
    return BatchConfig(*batchconfig);
}

ShareConfig ShareConfigTranslate(EngineShareConfig engine_shareconfig)
{
    return ShareConfig(engine_shareconfig);
}

ShareConfig ShareConfigTranslate(EngineShareConfig* engine_shareconfig)
{
    return ShareConfig(*engine_shareconfig);
}