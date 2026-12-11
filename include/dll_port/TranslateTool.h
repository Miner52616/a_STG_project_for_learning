#pragma once
#include <SFML/Graphics.hpp>
#include "EngineSDK/EngineBulletConfig.h"
#include "EngineSDK/EngineEffectConfig.h"
#include "EngineSDK/EngineBatchConfig.h"
#include "EngineSDK/EngineMathematics.h"
#include "packages/BulletConfig.h"
#include "packages/EffectConfig.h"
#include "packages/BatchConfig.h"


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