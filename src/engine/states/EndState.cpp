#include "engine/states/EndState.h"
#include "engine/core/Application.h"
#include "engine/states/GameState.h"
#include "engine/states/ReplayState.h"
#include <iostream>

EndState::EndState(Application &app,GameState& gamestate):
    ButtonState(app,EndButtonNum),gamestate_(gamestate),title_(app.assets_resource_.mainFont_),title2_(app.assets_resource_.mainFont_),title3_(app.assets_resource_.mainFont_)
{
    title_.setTextText("满身疮痍！");
    title_.setTextSize(60);
    title_.setTextPosition({100,600});
    title2_.setTextText("Game Over");
    title2_.setTextSize(30);
    title2_.setTextPosition({350,660});
    title3_.setTextText(" ");
    title3_.setTextSize(30);
    title3_.setTextPosition({100,670});

    buttonlist_[0].setButtonText("Continue");
    buttonlist_[0].setButtonPosition({100,700});

    buttonlist_[1].setButtonText("Save Replay");
    buttonlist_[1].setButtonPosition({100,800});

    buttonlist_[2].setButtonText("Return to title");
    buttonlist_[2].setButtonPosition({100,900});
    
    for(int i=1;i<=EndButtonNum;i++)
    {
        buttonlist_[i-1].setButtonShake(5,15);
    }

    if(gamestate_.getReplayMode())
    {
        buttonlist_[0].setButtonLock(locked);
        buttonlist_[1].setButtonLock(locked);
        focus_=3;
        title_.setTextText("回放播放完毕");
        title2_.setTextPosition({350,640});
        title2_.setTextText("Replay End");
        title3_.setTextText(" ");
    }
    else
    {
        if(gamestate_.getLife()<0)
        {
            buttonlist_[0].setButtonLock(unlocked);
            if(gamestate_.isContinued())
            {
                title_.setTextText("再次满身疮痍！因为续关了，不可保存Replay");
                buttonlist_[1].setButtonLock(locked);
            }
        }
        else
        {
            buttonlist_[0].setButtonLock(locked);
            if(gamestate_.isContinued())
            {
                focus_=3;
                buttonlist_[1].setButtonLock(locked);
                title_.setTextText("游戏结束");
                title2_.setTextPosition({350,640});
                title2_.setTextText("Game Over");
                title3_.setTextText("争取下次不续关通关吧！");
            }
            else
            {
                focus_=3;
                title_.setTextText("游戏通关！");
                title2_.setTextPosition({350,640});
                title2_.setTextText(" Game Clear");
                title3_.setTextText("manual中ending现已解锁！");
            }
        }
    }
}

void EndState::HandleEvent(sf::RenderWindow& window,const sf::Event::KeyPressed& key)
{

    if(key.code==sf::Keyboard::Key::Down)
    {
       do
       {
            focus_=(focus_%EndButtonNum)+1;
       }while(buttonlist_[focus_-1].getButtonLocked()==locked);
       buttonlist_[focus_-1].shake();
    }

    if(key.code==sf::Keyboard::Key::Up)
    {
       do
       {
            focus_--;
            if(focus_<1)
            {
                focus_=focus_+EndButtonNum;
            }
       }while(buttonlist_[focus_-1].getButtonLocked()==locked);
       buttonlist_[focus_-1].shake();
    }
    
    if((key.code==sf::Keyboard::Key::X)||(key.code==sf::Keyboard::Key::Escape))
    {
        focus_=EndButtonNum;
        buttonlist_[focus_-1].shake();
    }

    if(key.code==sf::Keyboard::Key::Z)
    {
        switch (focus_)
        {
            case 1:
            {
                gamestate_.setLife(2);
                gamestate_.setScore(0);
                app_.stack_.popRequest();
                break;
            }
            
            case 2:
            {
                app_.stack_.pushRequest(std::make_unique<ReplayState>(app_,&gamestate_));
                break;
            }

            case 3:
            {
                app_.stack_.clearRequest();
                break;
            }
        default:
            break;
        }
    }
}

void EndState::render(sf::RenderWindow& window)
{
    ButtonState::render(window);
    title_.DrawText(window);
    title2_.DrawText(window);
    title3_.DrawText(window);
}