#include "DLLSpells.h"
#include "sdk/EngineMathematics.h"
#include "sdk/EngineBulletConfig.h"

DLLNonSpell2::DLLNonSpell2(EngineResource resource,EngineRunTimeAPI api):
    EngineBehavior(resource,api),
    bulletconfig_(api_.getAssetResource(resource.resource_,"bullet_sheet")),
    shoot_clock_(1),shoot_num_(75),shoot_num2_(15)
{
    shoot_num_.reset();
    shoot_num2_.reset();
    get_center=false;
    bullet_num_=13;
    group_num_=10;
    gap_=15;
    rotate_degree_=3;
    shoot_num2_.set_target(bullet_num_);
    shoot_num_.set_target(5*bullet_num_);
    delaytime_=90;
    bullet_direction_={0,1};
    bullet_direction2_={0,1};
    direction_list.resize(group_num_);
    for(int i=1;i<=group_num_;i++)
    {
        direction_list[i-1]=miner::roundwithCenter({0,0},{0,1},i*360/group_num_);
    }

    start_position_={385,200};
    set_direction_=miner::roundwithCenter({0,0},{0,1},18);
    bullet_direction_=miner::roundwithCenter({0,0},set_direction_,-18);
    bullet_direction2_=miner::roundwithCenter({0,0},set_direction_,-162+(-rotate_degree_*(bullet_num_-1)));

    setBulletConfig();
}

void DLLNonSpell2::setBulletConfig()
{
    bulletconfig_.r_=5;
    bulletconfig_.v_=0.5;
    bulletconfig_.a_=0.05;
    bulletconfig_.v2_=4;
    bulletconfig_.a2_=-0.08;
    bulletconfig_.v3_=6.4;
    bulletconfig_.direction2_={0,1};
    bulletconfig_.clock1_.set_target(30);
    bulletconfig_.clock1_.reset();
    bulletconfig_.clock2_.set_target(80);
    bulletconfig_.clock2_.reset();
    bulletconfig_.clock3_.reset();
    bulletconfig_.bullet_index_={6,8};
    bulletconfig_.bulletclass_=EngineBulletClasses::DirectBullet3;
    bulletconfig_.bulletbehavior_=EngineBulletBehavior::Rotate;
}

void DLLNonSpell2::reset()
{
    shoot_num_.reset();
    shoot_num2_.reset();
    get_center=false;

    shoot_num2_.set_target(bullet_num_);
    shoot_num_.set_target(5*bullet_num_);
    delaytime_=90;
    bullet_direction_={0,1};
    bullet_direction2_={0,1};
    direction_list.resize(group_num_);
    for(int i=1;i<=group_num_;i++)
    {
        direction_list[i-1]=miner::roundwithCenter({0,0},{0,1},i*360/group_num_);
    }

    start_position_={385,200};
    set_direction_=miner::roundwithCenter({0,0},{0,1},18);
    bullet_direction_=miner::roundwithCenter({0,0},set_direction_,-18);
    bullet_direction2_=miner::roundwithCenter({0,0},set_direction_,-162+(-rotate_degree_*(bullet_num_-1)));

    setBulletConfig();
}

void DLLNonSpell2::update()
{
    if(!shoot_num_.get_condition())
    {
        if(!get_center)
        {
            center_=api_.getPosition(resource_.entity_);
            Vector2f direction=miner::roundwithCenter({0,0},{1,0},-54);
            start_position_=center_+(float)((gap_*(bullet_num_-1)/2)/0.95106)*direction;

            get_center=true;
        }

        if(shoot_clock_.get_condition())
        {
            if(shoot_num2_.get_condition())
            {
                shoot_num2_.reset();

                set_direction_=miner::roundwithCenter({0,0},set_direction_,144);
                bullet_direction_=miner::roundwithCenter({0,0},set_direction_,-18);
                bullet_direction2_=miner::roundwithCenter({0,0},set_direction_,-162+(-rotate_degree_*(bullet_num_-1)));
            }

            shoot_clock_.reset();
            bulletconfig_.spawn_point_=start_position_;

            bulletconfig_.clock3_.set_target(delaytime_);
            for(int i=1;i<=group_num_/2;i++)
            {
                bulletconfig_.direction2_=direction_list[2*i-1];
                bulletconfig_.direction_=bullet_direction_;
                api_.createBullet(resource_.resource_,&bulletconfig_,&effectconfig_);
                //resource_->bulletmanager_.add_process(&bulletconfig_,&effectconfig_);
            }
            for(int i=1;i<=group_num_/2;i++)
            {
                bulletconfig_.direction2_=direction_list[2*i-2];
                bulletconfig_.direction_=bullet_direction2_;
                api_.createBullet(resource_.resource_,&bulletconfig_,&effectconfig_);
                //resource_->bulletmanager_.add_process(&bulletconfig_,&effectconfig_);
            }

            //resource_->bulletmanager_.add_process(&bulletconfig_);

            bullet_direction_=miner::roundwithCenter({0,0},bullet_direction_,rotate_degree_);
            bullet_direction2_=miner::roundwithCenter({0,0},bullet_direction2_,rotate_degree_);
            start_position_=start_position_+gap_*set_direction_;

            shoot_num_.count();
            shoot_num2_.count();
            delaytime_=delaytime_-shoot_clock_.get_target();
        }
        shoot_clock_.count();
    }
}

void DLLNonSpell2::registerBehavior(const EngineRegisterAPI* engineAPI)
{
    engineAPI->registerBehavior_(engineAPI->scriptloader_,"DLLNonSpell2",creator,destroy);
}

EngineBehavior* creator(EngineResource resource,EngineRunTimeAPI api,const sol::table& table)
{
    std::cout<<"            DLLNonSpell2"<<std::endl;
    return new DLLNonSpell2(resource,api);
}

void destroy(EngineBehavior* behavior)
{
    delete behavior;
}