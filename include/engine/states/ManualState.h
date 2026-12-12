#pragma once
#include "engine/basicstates/TextState.h"
#include "engine/ui/Button.h"

//总页数为5
constexpr int ManPageNum=8;

//游戏说明页
class ManualState:public TextState<ManualState>
{
private:
    std::vector<Button> buttonlist_;
    int manual_page_num_=ManPageNum;

public:
    using TextState<ManualState>::HandleEvent;
    ManualState(Application &app);  //初始化各页，初始化各页的各文字
    void update() override;
    void render(sf::RenderWindow& window) override;
    void HandleEvent(sf::RenderWindow& window,const sf::Event::KeyPressed&);  //处理“按钮按下”事件
};