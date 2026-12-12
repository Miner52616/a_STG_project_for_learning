#pragma once
#include <SFML/Graphics.hpp>
#include "sdk/EngineBulletConfig.h"
#include "sdk/EngineEffectConfig.h"
#include "sdk/EngineBatchConfig.h"
#include "sdk/EngineMathematics.h"
#include "engine/packages/BulletConfig.h"
#include "engine/packages/EffectConfig.h"
#include "engine/packages/BatchConfig.h"


sf::Vector2f VectorTranslate(Vector2f vector);
sf::Vector2i VectorTranslate(Vector2i vector);

BulletConfig BulletConfigTranslate(EngineBulletConfig bulletconfig);
BulletConfig BulletConfigTranslate(EngineBulletConfig* bulletconfig);

EffectConfig EffectConfigTranslate(EngineEffectConfig effectconfig);
EffectConfig EffectConfigTranslate(EngineEffectConfig* effectconfig);

BatchConfig BatchConfigTranslate(EngineBatchConfig batchconfig);
BatchConfig BatchConfigTranslate(EngineBatchConfig* batchconfig);

ShareConfig ShareConfigTranslate(EngineShareConfig shareconfig);
ShareConfig ShareConfigTranslate(EngineShareConfig* shareconfig);