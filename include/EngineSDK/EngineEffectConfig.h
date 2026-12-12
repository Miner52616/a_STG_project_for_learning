#pragma once
#include "EngineSDK/EngineMathematics.h"

enum class EngineEffectType
{
    LeiTan_Air=0,
    Bullet_Air=1,
    PlayerBullet_Air=2,
    VoidUpdate=3,
};

class EngineEffectConfig
{
public:
    Vector2f spawn_point_={0,0};
    EngineEffectType effecttype_=EngineEffectType::LeiTan_Air;
    long long int time_=48;
    float a_=0;
    float v_=0;
    float v2_=0;
    int color_alpha_=255;
    Vector2f direction_={0,0};
    void* texture_=nullptr;
    int texturelist_size_=0;
    int current_texture_num_=0;
    bool random_rotate_=true;
    Vector2i effect_index_={1,1};
    bool isText=false;
    //Font* font_;
    //std::string text_=" ";
    //int text_size_=15;
    //std::vector<Texture*> texturelist_;
};