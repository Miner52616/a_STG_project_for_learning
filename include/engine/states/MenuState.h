#pragma  once
#include "engine/basicstates/ButtonState.h"
#include "engine/overlays/overlays/RecShape1.h"
#include "engine/overlays/overlays/Curtain1.h"
#include "engine/overlays/overlays/texturecurtains/StarCurtain.h"
#include "sdk/tools/Clock.h"
#include "engine/ui/Text.h"

//总按钮数为4
constexpr int MenuButtonNum=6;

//主菜单页面
class MenuState:public ButtonState<MenuState>
{
private:
    int current_phase_;
    Clock clock_;
    RecShape1 rec_;
    Curtain1 curtain_;
    //StarCurtain star_curtain_;
    StarCurtain2 star_curtain2_;

    Text title_;
    Text text1_;
    Text text2_;
    Text text3_;
    Text text4_;


public:
    using ButtonState<MenuState>::HandleEvent;
    MenuState(Application &app);  //初始化所有按钮的属性
    void processEvent(sf::RenderWindow& window,const std::optional<sf::Event> event) override;
    void update() override;
    void render(sf::RenderWindow& window) override;
    void HandleEvent(sf::RenderWindow& window,const sf::Event::KeyPressed&);  //处理“按键按下”事件
};