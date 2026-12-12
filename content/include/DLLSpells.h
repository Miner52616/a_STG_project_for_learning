#pragma once
#include "sdk/EngineBehavior.h"
#include "sdk/EngineMathematics.h"
#include "sdk/EngineBulletConfig.h"
#include "sdk/ContentAPI.h"
#include <vector>

class DLLNonSpell2:public EngineBehavior
{
private:
    EngineBulletConfig bulletconfig_;

    int bullet_num_;//星星的一条边有几颗子弹
    int group_num_;//一共有多少颗星星
    float gap_;//星星的边的子弹的间隔
    int delaytime_;//星星整体向指定位置发射的延迟时间（开始静止的时间），时间从开始画星计时，delaytime内务必要保证把星画完
    bool get_center;//画星仅获取一次center保证画星不会受到boss移动影响
    float rotate_degree_;//每条边上相邻两个子弹的直线轨迹角度，调整可调整扇形展开大小

    Vector2f center_;
    Vector2f start_position_;
    Vector2f set_direction_;
    Vector2f bullet_direction_;
    Vector2f bullet_direction2_;
    std::vector<Vector2f> direction_list;

    Clock shoot_clock_;
    Clock shoot_num_;
    Clock shoot_num2_;

private:
    void setBulletConfig();
    void reset();
public:
    DLLNonSpell2(EngineResource resource,EngineRunTimeAPI api);
    void update() override;

    static void registerBehavior(const EngineRegisterAPI* engineAPI);
};

EngineBehavior* creator(EngineResource resource,EngineRunTimeAPI api,const sol::table& table);
void destroy(EngineBehavior* behavior);