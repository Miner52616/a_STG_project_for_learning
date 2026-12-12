#include "engine/core/Application.h"
//#include "engine/core/StateStack.h"
#include "engine/states/MenuState.h"
#include <iostream>

Application::Application():
    stack_(*(this)),
    window_(sf::VideoMode({1280,960}),"thssm_0.1.2.0"),
    performance_(assets_resource_.mainFont_),
    frame_limiter_(60.0),
    asset_register_loader_(lua_,assets_resource_),
    dll_register_loader_(lua_,dll_content_list_)
{
    window_.setVerticalSyncEnabled(false);
    //window_.setFramerateLimit(60);
    window_.setFramerateLimit(0);
    gameview_.setSize({1280,960});
    gameview_.setCenter({640,480});
    applyLetterBox();
    window_.setView(gameview_);
    stack_.push(std::make_unique<MenuState>(*this));

    //color_flip_.loadFromFile("assets/shaders/ColorFlip.frag",sf::Shader::Type::Fragment);

    loadSetting();
    history_data_=lua_.loadSave();
    debug_=lua_.loadDebug();
    performance_.setActive(debug_.debug_information_);
    asset_register_loader_.loadAssets("lua_files/assets.lua");
    dll_register_loader_.loadDll("lua_files/dlls.lua");

    std::cout <<"------------------------------------------"<<std::endl;
    std::cout <<"Playing Manual"<<std::endl;
    std::cout <<std::endl;
    std::cout <<"UP / DOWN / LEFT / RIGHT: select buttons"<<std::endl;
    std::cout <<"Z: confirm"<<std::endl;
    std::cout <<"ESC / X: return,or select the last button"<<std::endl;
    std::cout <<std::endl;
    std::cout <<"more infomation please read ""Manual"" in game!"<<std::endl;
    std::cout <<"------------------------------------------"<<std::endl;
    std::cout <<std::endl;
    //std::cout <<history_data_.high_score_<<std::endl;
    //std::cout <<history_data_.cleared_<<std::endl;
}

void Application::loadSetting()
{
    lua_.loadScript("lua_files/setting.lua");
    sol::table setting_table=lua_.lua()["setting"];
    int setting_size=setting_table.size();

    for(int i=1;i<=setting_size;i++)
    {
        sol::table setting=setting_table[i];
        std::string name=setting["name"];
        bool state=setting["state"];
        setting_[name]=state;
    }
}

void Application::run()
{
    while(isRunning())
    {
        processEvent();
        update();
        render();
        end_operation();
    }

    performance_.save();
}

bool Application::isRunning() const
{
    return window_.isOpen();
}

void Application::processEvent()
{
    //状态栈逐个处理事件
    while(const auto event=window_.pollEvent())
    {
        stack_.processEvent(window_,event);
    }
}

void Application::update()
{
    stack_.update();
}

void Application::render()
{
    window_.clear();
    stack_.render(window_);
    performance_.render(window_);
    if(stack_.getCurrentState()==State_Type::GameState)
    {
        performance_.startWorktime(Clock_List::DISPLAY_CLOCK2);
    }
    window_.display();
    display_fps_.update();
    frame_limiter_.wait();
    if(stack_.getCurrentState()==State_Type::GameState)
    {
        performance_.endWorktime(Clock_List::DISPLAY_CLOCK2);
    }
}

void Application::end_operation()
{
    if(stack_.getCurrentState()==State_Type::GameState)
    {
        performance_.calculate_worktime();
    }
    stack_.applyStateChanges();
}

void Application::applyLetterBox()
{
    float windowRatio =
        window_.getSize().x / static_cast<float>(window_.getSize().y);
    float viewRatio =
        gameview_.getSize().x / gameview_.getSize().y;

    float sizeX = 1.f;
    float sizeY = 1.f;
    float posX = 0.f;
    float posY = 0.f;

    if (windowRatio > viewRatio)
    {
        sizeX = viewRatio / windowRatio;
        posX = (1.f - sizeX) / 2.f;
    }
    else
    {
        sizeY = windowRatio / viewRatio;
        posY = (1.f - sizeY) / 2.f;
    }

    gameview_.setViewport(sf::FloatRect({posX, posY},{sizeX, sizeY}));
}