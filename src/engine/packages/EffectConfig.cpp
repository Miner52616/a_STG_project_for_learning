#include "engine/packages/EffectConfig.h"
#include "engine/dll_port/TranslateTool.h"

EffectConfig::EffectConfig(sf::Texture& texture):
    texture_(&texture)
{
    ;
}

EffectConfig::EffectConfig(EngineEffectConfig engineeffectconfig):
    spawn_point_(VectorTranslate(engineeffectconfig.spawn_point_)),
    effecttype_(static_cast<EffectType>(engineeffectconfig.effecttype_)),
    time_(engineeffectconfig.time_),
    a_(engineeffectconfig.a_),
    v_(engineeffectconfig.v_),
    v2_(engineeffectconfig.v2_),
    color_alpha_(static_cast<uint8_t>(engineeffectconfig.color_alpha_)),
    direction_(VectorTranslate(engineeffectconfig.direction_)),
    texture_(reinterpret_cast<sf::Texture*>(engineeffectconfig.texture_)),
    texturelist_size_(engineeffectconfig.texturelist_size_),
    current_texture_num_(engineeffectconfig.current_texture_num_),
    random_rotate_(engineeffectconfig.random_rotate_),
    effect_index_(VectorTranslate(engineeffectconfig.effect_index_))
{
    ;
}

OverlayConfig::OverlayConfig(const sf::Texture& texture):
    texture_(texture)
{
    ;
}