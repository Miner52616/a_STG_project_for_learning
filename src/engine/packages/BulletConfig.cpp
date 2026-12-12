#include "engine/packages/BulletConfig.h"
#include "engine/dll_port/TranslateTool.h"

ShareConfig::ShareConfig()
{
    ;
}

ShareConfig::ShareConfig(EngineShareConfig engine_shareconfig)
{
    batch_=reinterpret_cast<Batch*>(engine_shareconfig.batch_);
    active_=engine_shareconfig.active_;
    phase_=engine_shareconfig.phase_;
    trigger_=engine_shareconfig.trigger_;
}

BulletConfig::BulletConfig(sf::Texture& texture):
    texture_(&texture),clock1_(10),clock2_(0),clock3_(0)
{
    ;
}

BulletConfig::BulletConfig(EngineBulletConfig enginebulletconfig):
    clock1_(enginebulletconfig.clock1_),
    clock2_(enginebulletconfig.clock2_),
    clock3_(enginebulletconfig.clock3_)
{
    x_=enginebulletconfig.x_;
    v_=enginebulletconfig.v_;
    a_=enginebulletconfig.a_;
    a2_=enginebulletconfig.a2_;
    v2_=enginebulletconfig.v2_;
    v3_=enginebulletconfig.v3_;
    rotate_angle_=enginebulletconfig.rotate_angle_;
    rotate_angle2_=enginebulletconfig.rotate_angle2_;
    r_=enginebulletconfig.r_;
    r2_=enginebulletconfig.r2_;
    damage_=enginebulletconfig.damage_;
    angle_=enginebulletconfig.angle_;
    angle2_=enginebulletconfig.angle2_;
    bullet_num_=enginebulletconfig.bullet_num_;
    random_son_direction_=enginebulletconfig.random_son_direction_;
    not_clear_=enginebulletconfig.not_clear_;
    self_phase_=enginebulletconfig.self_phase_;
    color_alpha_=static_cast<uint8_t>(enginebulletconfig.color_alpha_);
    //clock1_.reset();
    //clock2_.reset();
    //clock3_.reset();
    direction_=VectorTranslate(enginebulletconfig.direction_);
    direction2_=VectorTranslate(enginebulletconfig.direction2_);
    spawn_point_=VectorTranslate(enginebulletconfig.spawn_point_);
    center_point_=VectorTranslate(enginebulletconfig.center_point_);
    center_point2_=VectorTranslate(enginebulletconfig.center_point2_);
    target_point_=VectorTranslate(enginebulletconfig.target_point_);
    target_point2_=VectorTranslate(enginebulletconfig.target_point2_);
    target_point3_=VectorTranslate(enginebulletconfig.target_point3_);
    bulletclass_=static_cast<BulletClasses>(enginebulletconfig.bulletclass_);
    bulletbehavior_=static_cast<BulletBehavior>(enginebulletconfig.bulletbehavior_);
    bulletbehavior2_=static_cast<BulletBehavior>(enginebulletconfig.bulletbehavior2_);
    bulletsize_=static_cast<BulletSize>(enginebulletconfig.bulletsize_);
    bullet_index_=VectorTranslate(enginebulletconfig.bullet_index_);
    bullet_index2_=VectorTranslate(enginebulletconfig.bullet_index2_);
    specialized_update_func_=reinterpret_cast<void(*)(Bullet&,YellowPage*,Resource*)>(enginebulletconfig.specialized_update_func_);
    shareconfig_=ShareConfigTranslate(enginebulletconfig.shareconfig_);
    texture_=reinterpret_cast<sf::Texture*>(enginebulletconfig.texture_);
}

void BulletConfig::setClock1(int target)
{
    clock1_.set_target(target);
    clock1_.reset();
}