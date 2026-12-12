#pragma once
#include "engine/core/LuaManager.h"
#include <SFML/Graphics.hpp>
#include "engine/core/StateStack.h"
#include "engine/packages/AssetsResource.h"
#include "engine/core/FrameLimiter.h"
#include "engine/core/Performance.h"
#include "engine/dll_port/AssetRegisterLoader.h"
#include "engine/dll_port/DllRegisterLoader.h"
#include "engine/mathematics/FPS_Monitor.h"
#include "sdk/ContentAPI.h"
#include <vector>

//应用，整个游戏就是一个应用的实例
class Application
{
public:
    //字体，图片，遮罩，存档配置资源
    //其它资源通过application指针或者引用使用
    AssetsResource assets_resource_;
    std::vector<ContentAPI> dll_content_list_;

    SaveData history_data_;
    Debug debug_;
    std::unordered_map<std::string,bool> setting_;
    FrameLimiter frame_limiter_;
    FPS_Monitor display_fps_;

public:
    //窗口与应用系统资源/系统本身
    //窗口资源需要作为参数传入使用，以明确窗口
    sf::View gameview_;
    sf::RenderWindow window_;
    LuaManager lua_;
    StateStack stack_;
    Performance performance_;

private:
    AssetRegisterLoader asset_register_loader_;
    DllRegisterLoader dll_register_loader_;


private:
    void loadSetting();
private:
    bool isRunning() const;  //窗口是否还在打开着
    void processEvent();  //处理产生的所有事件
    void update();  //统一更新属性
    void render();  //统一渲染至屏幕
    void end_operation();  //一套流程中最后的操作
public:
    Application();  //初始化窗口属性，初始化资源加载，初始化状态栈
    void run();//app运行主循环
    void applyLetterBox();
};