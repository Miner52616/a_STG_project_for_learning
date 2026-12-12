#include "engine/states/ManualState.h"
#include "engine/core/Application.h"
#include <iostream>
#include <sol/sol.hpp>

ManualState::ManualState(Application &app):
    TextState(app,ManPageNum)
{   
    auto& lua=app_.lua_;
    lua.loadScript("lua_files/manual.lua");
    
    sol::table manual=lua.lua()["manual"];
    int manual_size=manual.size();

    setPagelistLength(manual_size);
    manual_page_num_=manual_size;

    for(;buttonlist_.size()<manual_size;)
    {
        buttonlist_.emplace_back(font_);
    }
    for(int i=1;i<=manual_size;i++)
    {
        sol::table page=manual[i];
        buttonlist_[i-1].setButtonText(page["button"]);
    }

    for(int i=1;i<=manual_size;i++)
    {
        buttonlist_[i-1].setButtonPosition({30,150+i*50});
        buttonlist_[i-1].setButtonSize(30);
        buttonlist_[i-1].setButtonShake(5,15);
    }

    for(int i=1;i<=manual_size;i++)
    {
        sol::table page=manual[i];
        sol::table texts=page["texts"];
        int texts_length=texts.size();

        pagelist_[i-1].setTextlistLength(texts_length+1);
        pagelist_[i-1].setTextText(1,page["title"]);
        pagelist_[i-1].setTextPosition(1,{350,120});
        pagelist_[i-1].setTextSize(1,40);

        for(int j=1;j<=texts_length;j++)
        {
            pagelist_[i-1].setTextText(j+1,texts[j]);
            pagelist_[i-1].setTextPosition(j+1,{350,200+float(j-1)*40});
            pagelist_[i-1].setTextSize(j+1,30);
        }
    }

    if(app_.history_data_.cleared_)
    {
        buttonlist_[buttonlist_.size()-1].setButtonLock(unlocked);
    }
    else
    {
        buttonlist_[buttonlist_.size()-1].setButtonLock(locked);
    }
}

void ManualState::update()
{
    TextState::update();
    for(int i=1;i<=buttonlist_.size();i++)
    {
        buttonlist_[i-1].setButtonFocused(not_befocused);
    }
    buttonlist_[focus_-1].setButtonFocused(befocused);
    for(int i=1;i<=buttonlist_.size();i++)
    {
        buttonlist_[i-1].update();
    }
}

void ManualState::render(sf::RenderWindow& window)
{
    TextState::render(window);
    for(int i=1;i<=buttonlist_.size();i++)
    {
        window.draw(buttonlist_[i-1].getButtonText_());
    }
}

void ManualState::HandleEvent(sf::RenderWindow& window,const sf::Event::KeyPressed& key)
{
    if(key.code==sf::Keyboard::Key::Down)
    {
        do
        {
            focus_=(focus_%manual_page_num_)+1;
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
                focus_=focus_+manual_page_num_;
            }
        }while(buttonlist_[focus_-1].getButtonLocked()==locked);
        buttonlist_[focus_-1].shake();
    }

    if((key.code==sf::Keyboard::Key::X)||(key.code==sf::Keyboard::Key::Escape))
    {
        app_.stack_.popRequest();
    }
}