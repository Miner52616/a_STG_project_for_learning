#pragma once
#include <SFML/Graphics.hpp>
#include "EngineSDK/EngineEffectConfig.h"

enum class EffectType
{
    LeiTan_Air=0,
    Bullet_Air=1,
    PlayerBullet_Air=2,
    VoidUpdate=3,
};

enum class OverlayType
{
    Picture_Overlay,
    Text_Overlay
};

class EffectConfig
{
public:
    sf::Vector2f spawn_point_={0,0};
    EffectType effecttype_=EffectType::LeiTan_Air;
    long long int time_=48;
    float a_=0;
    float v_=0;
    float v2_=0;
    uint8_t color_alpha_=255;
    sf::Vector2f direction_={0,0};
    sf::Texture* texture_;
    int texturelist_size_=0;
    int current_texture_num_=0;
    bool random_rotate_=true;
    sf::Vector2i effect_index_={1,1};
    bool isText=false;
    //sf::Font* font_;
    std::string text_=" ";
    int text_size_=15;
    //std::vector<sf::Texture*> texturelist_;

public:
    EffectConfig(sf::Texture& texture_);
    EffectConfig(EngineEffectConfig engineeffectconfig);
};

class OverlayConfig
{
public:
    sf::Vector2f spawn_position_={0,0};
    sf::Vector2f target_position_={0,0};
    OverlayType overlaytype_=OverlayType::Picture_Overlay;
    float v1_=12;
    float v2_=5;
    std::string text_=" ";
    bool change_origin_=false;
    int text_size_=30;
    uint8_t color_alpha_=255;
    int time_=99999;
    const sf::Texture& texture_;

    sf::Vector2f direction_;
    sf::Vector2f center_position_;
    
public:
    OverlayConfig(const sf::Texture& texture);
};