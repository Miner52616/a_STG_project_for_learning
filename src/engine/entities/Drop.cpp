#include "engine/entities/Drop.h"
#include "engine/entities/Player.h"
#include "engine/behaviors/behaviors/DropMove1.h"
#include "engine/behaviors/behaviors/AimMove1.h"
#include "engine/packages/AssetsResource.h"
#include "engine/manager/EffectManager.h"
#include "engine/mathematics/mathematics.h"
#include "engine/ui/NumLine1.h"

Drop::Drop(const sf::Texture &texture):
    Entity(texture),getbox_r_(80),phase_(1),v1_(-5),v2_(10),v2final_(30),a_(0.1),
    effectconfig_(resource_->app_.effectsheetTexture_)
{
    setEffectConfig();
}

Drop::Drop(const sf::Texture &texture,Resource* resource,YellowPage* yellowpage):
    Entity(texture),
    resource_(resource),yellowpage_(yellowpage),
    getbox_r_(80),phase_(1),v1_(-5),v2_(10),v2final_(30),a_(0.1),
    effectconfig_(resource_->app_.effectsheetTexture_)
{
    setEffectConfig();
}

void Drop::setEffectConfig()
{
    effectconfig_.isText=true;
    effectconfig_.effecttype_=EffectType::VoidUpdate;
}

void Drop::setResource(Resource* resource)
{
    resource_=resource;
}

void Drop::setYellowPage(YellowPage* yellowpage)
{
    yellowpage_=yellowpage;
}

void Drop::setType(DropType type)
{
    type_=type;
}

DropType Drop::getType()
{
    return type_;
}

void Drop::setPhase(int phase)
{
    phase_=phase;
    //std::cout<<"set phase success"<<std::endl;
}

void Drop::setMove(std::shared_ptr<Behavior> move1,std::shared_ptr<Behavior> move2)
{
    move1_=move1;
    move2_=move2;
}

void Drop::markDead()
{
    dead_=true;
}

int Drop::getGetbox_r()
{
    return getbox_r_;
}

bool Drop::isDead()
{
    return dead_;
}

bool Drop::isGot()
{
    if(phase_==1)
    {
        return false;
    }
    else
    {
        return true;
    }
}

void Drop::setScore(int score)
{
    score_=score;
}

void Drop::update()
{
    store_position();
    //std::cout<<phase_<<std::endl;
    switch(phase_)
    {
        case 1:
        {
            //move1_->update();//后续如果需要再加入可组合行为
            setPosition({getPosition().x,getPosition().y+v1_});
            v1_=v1_+a_;
            if(v1_>=6)
            {
                v1_=6;
            }
            v2final_=((yellowpage_->player_->getPosition()-getPosition()).length())/(getbox_r_/v2_);
            if(v2final_>=20)
            {
                v2final_=20;
            }
            //std::cout<<"drop move success"<<std::endl;
            break;      
        }
        case 2:
        {
            //move2_->update();
            //resource_->player_->getPosition();
            //sf::Vector2f p=getPosition()+v2_*((resource_->player_->getPosition()-getPosition())/((resource_->player_->getPosition()-getPosition()).length()));
            setPosition(getPosition()+v2final_*((yellowpage_->player_->getPosition()-getPosition())/((yellowpage_->player_->getPosition()-getPosition()).length())));
            //std::cout<<"aim move success"<<std::endl;
            break;
        }
    }

    setMiddlePosition();

    if(getPosition().y>=950)
    {
        markDead();
    }
    //std::cout<<"update success"<<std::endl;
}

void Drop::drawtexture(sf::RenderTexture& texture)
{
    texture.draw(picture_);
}

void Drop::score()
{
    switch (getType())
    {
    case DropType::Score:
        score_=the_min(500,750*((900-getPosition().y)/900))+500;
        yellowpage_->score_line_.setCurrentNum(yellowpage_->score_line_.getCurrentNum()+score_);
        effectconfig_.spawn_point_=getPosition();
        effectconfig_.text_=numberToChinese(score_);
        resource_->effectmanager_.add_process(&effectconfig_);
        break;

    case DropType::Power:
        score_=5;
        yellowpage_->power_line_.setCurrentNum(yellowpage_->power_line_.getCurrentNum()+score_);
        break;

    default:
        break;
    }
}