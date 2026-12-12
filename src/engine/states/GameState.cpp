#include "engine/states/GameState.h"
#include "engine/states/PauseState.h"
#include "engine/states/EndState.h"
#include "engine/phases/phases/MidPhase.h"
#include "engine/phases/phases/VoidPhase.h"
#include "engine/phases/phases/BossPhase.h"
#include "engine/core/Application.h"
#include "engine/collision/CollisionCheck.h"
#include "engine/mathematics/mathematics.h"
#include "engine/core/EngineAPI.h"
#include <iostream>
#include <fstream>

GameState::GameState(Application &app,std::string path):
    State(app),
    //key_frame_interpolation_(app.debug_.key_frame_interpolation_),
    //current_interpolation_(key_frame_interpolation_),
    //replay_mode_(replay_mode),
    path_(path),
    frame_(0),
    high_score_(0),
    score_(0),
    difficulty_(app_.assets_resource_.mainFont_),
    high_score_line_(app_.assets_resource_.mainFont_),
    score_line_(app_.assets_resource_.mainFont_),
    power_line_(app_.assets_resource_.mainFont_),
    graze_line_(app_.assets_resource_.mainFont_),
    bullet_line_(app_.assets_resource_.mainFont_),
    effect_line_(app_.assets_resource_.mainFont_),
    fps_line_(app_.assets_resource_.mainFont_),
    render_fps_line_(app_.assets_resource_.mainFont_),
    replay_speed_line_(app_.assets_resource_.mainFont_),
    replay_speed_line2_(app_.assets_resource_.mainFont_),
    life_line_(app_.assets_resource_.mainFont_,app_.assets_resource_.lifeUI_),
    bomb_line_(app_.assets_resource_.mainFont_,app_.assets_resource_.bombUI_),
    outline1_({75,30},{845,930},5,sf::Color::Black,sf::Color(128,128,128)),
    window_sprite_(game_window_.getTexture()),
    //origin_window_sprite_(origin_window_.getTexture()),
    star_curtain1_(app_.assets_resource_.curtain_texture1_),
    star_curtain2_(app_.assets_resource_.curtain_texture1_,app_.assets_resource_.color_flip_),
    star_curtain3_(app_.assets_resource_.curtain_texture1_,app_.assets_resource_.color_flip_),//屏幕区域反色，需要在每次整个window已经渲染完成之后再取texture，因此这个curtain的取texture更新放在render中
    bulletfactory_(app),
    effectfactory_(app),
    bulletmanager_(app,bulletlist_,bulletfactory_),
    batchmanager_(batchlist_,batchfactory_),
    dropmanager_(droplist_,dropfactory_),
    bombmanager_(bomblist_,bombfactory_),
    effectmanager_(effectlist_,overlaylist_,effectfactory_),
    collisionsystem_(bulletlist_,droplist_,bomblist_),
    phasecontroller_(phaselist_),
    scriptloader_(app_.lua_),
    engine_register_api_(&scriptloader_,registerBehavior)
{
    std::cout<<"/////////////////////////////////////////////////////////////"<<std::endl;
    std::cout<<"Game Loading..."<<std::endl;

    //**** 1 ui界面和游戏小窗基础设置
    //设置ui（ui完全不依赖资源）
    set_application();
    set_ui();
    set_gamewindow();
    std::cout<<"UI and Gamewindow Set"<<std::endl;

    //**** 2 各种资源包创建并初始化，同时创建好资源包需要的对象
    //初始化资源，资源包含各大manager和system的引用
    resource_=std::make_unique<Resource>(app.assets_resource_,app.debug_,bulletmanager_,dropmanager_,bombmanager_,effectmanager_,batchmanager_,collisionsystem_,phasecontroller_,keys_);
    std::cout<<"Resource Set"<<std::endl;

    //创建并初始化玩家对象
    set_player();
    std::cout<<"Player Set"<<std::endl;

    //初始化黄页，黄页包含ui和玩家指针（此时所有需要被访问的对象已经创建并初始化）
    yellowpage_=std::make_unique<YellowPage>(player_.get(),high_score_line_,score_line_,power_line_,graze_line_);
    player_->setYellowPage(yellowpage_.get());
    std::cout<<"YellowPage Set"<<std::endl;

    //至此广泛意义上的资源创建完成。后续直接创建对象

    //**** 3 为GameState中本身存在底层对象资源绑定
    //在资源创建前已经被创建对象的资源绑定
    bundle_resource();
    std::cout<<"Resource and YellowPage Bundle"<<std::endl;

    //**** 4 创建游戏对象。这部分是对象是写死在.cpp中而非通过脚本阅读创建的。现已不再使用
    //创建并初始化行为对象
    set_behavior();
    std::cout<<"Behavior Create and Initialize"<<std::endl;
    
    //创建并初始化敌人/Boss对象
    set_entity();
    std::cout<<"Entity Create and Initialize"<<std::endl;

    //创建并初始化游戏阶段对象
    set_phase();
    std::cout<<"Phase Create and Initialize"<<std::endl;

    //**** 5 根据对象间运行信息流上下级绑定。这部分针对写死在.cpp中的对象。现已不再使用
    bundle_leader_menber();
    std::cout<<"Leader and Member Bundle"<<std::endl;

    //**** 6 阅读脚本创建对象并且绑定上下级关系
    read_script();
    std::cout<<"Script Loaded"<<std::endl;

    std::cout<<"Game Prepared!"<<std::endl;
    std::cout<<"/////////////////////////////////////////////////////////////"<<std::endl;
}

GameState::~GameState()
{
    /*
    if(!replay_mode_)
    {
        //app_.lua_.writeReplay(replay_,seed_);
        //saveReplay("replay/replay.rep");
        
        std::string name="normal";
        name.resize(static_cast<std::size_t>(10),' ');
        if(saveReplay("replay/replay.rep.tmp",name))
        {
            replaceReplayFile("replay/replay.rep.tmp","replay/replay_1.rep");
        }
    }
        */
}

void GameState::set_application()
{
    //注册Dll中行为
    for(auto it=app_.dll_content_list_.begin();it!=app_.dll_content_list_.end();++it)
    {
        it->registerBehavior_(&engine_register_api_);
    }
    //设置窗口
    key_frame_interpolation_=app_.setting_["游戏与回放插帧"];
    current_interpolation_=key_frame_interpolation_;
    if(key_frame_interpolation_)
    {
        interpolation_num_=1;
        app_.frame_limiter_.resetFPS(120.0);
        //app_.window_.setFramerateLimit(120);
    }
    else
    {
        interpolation_num_=0;
        app_.frame_limiter_.resetFPS(60.0);
        //app_.window_.setFramerateLimit(60);
    }

    if(path_!=" ")
    {
        replay_mode_=true;
        loadReplay(path_);
        /*
        app_.lua_.loadScript("replay/replay.lua");
        
        sol::table replay=app_.lua_.lua()["replay"];
        seed_=replay["seed"];
        resetSeed(seed_);

        sol::table frame_information=replay["frame_information"];
        int frame_information_size=frame_information.size();
        for(int i=1;i<=frame_information_size;i++)
        {
            sol::table frame=frame_information[i];
            FrameInformation store;
            store.current_frame_=frame["current_frame"];
            store.keys_.key_Up_=frame["key_Up"];
            store.keys_.key_Down_=frame["key_Down"];
            store.keys_.key_Left_=frame["key_Left"];
            store.keys_.key_Right_=frame["key_Right"];
            store.keys_.key_LShift_=frame["key_LShift"];
            store.keys_.key_Z_=frame["key_Z"];
            store.keys_.key_X_=frame["key_X"];
            replay_.emplace_back(store);
        }
        frame_limit_=replay_.size();
        */
    }
    else
    {
        replay_.reserve(static_cast<std::uint32_t>(216000));//提前reserve一下replay保存容器，防止游戏中因为扩容内存分配而卡顿
        seed_=resetSeed();
    }
}

void GameState::set_ui()
{
    //初始化overlays
    //curtain_.setPosition({0,0});

    int num_x1=6;
    int num_y1=5;
    star_curtain1_.setNum(num_x1,num_y1);
    star_curtain1_.setR(240);
    star_curtain1_.setStart_Target({1280-0.5f*((float)1280/num_x1),960-0.5f*((float)960/num_y1)},{1880,-250},210);
    star_curtain1_.setEnable(true);

    int num_x2=9;
    int num_y2=8;
    star_curtain2_.setNum(num_x2,num_y2);
    star_curtain2_.setR(185);
    star_curtain2_.setStart_Target({1280-0.5f*((float)1280/num_x2),960-0.5f*((float)960/num_y2)},{1880,-250},210);
    star_curtain2_.setEnable(true);

    int num_x3=12;
    int num_y3=11;
    star_curtain3_.setNum(num_x3,num_y3);
    star_curtain3_.setR(120);
    star_curtain3_.setStart_Target({1280-0.5f*((float)1280/num_x3),960-0.5f*((float)960/num_y3)},{1880,-250},210);
    star_curtain3_.setEnable(true);
    star_curtain3_.setFlip(true);

    //初始化设置固定ui
    difficulty_.setTextPosition({960,20});
    difficulty_.setTextText("Phantasm");
    difficulty_.setTextSize(50);

    bullet_line_.setLinePosition({865,910});
    bullet_line_.setLineText("Bullet Num");
    bullet_line_.setCurrentNum(0);
    bullet_line_.setMaxNum(999999999);
    effect_line_.setLinePosition({865,860});
    effect_line_.setLineText("Effect Num");
    effect_line_.setCurrentNum(0);
    effect_line_.setMaxNum(999999999);
    render_fps_line_.setLinePosition({865,810});
    render_fps_line_.setLineText("Render Fps");
    render_fps_line_.setCurrentNum(0);
    render_fps_line_.setMaxNum(999999999);
    fps_line_.setLinePosition({865,760});
    fps_line_.setLineText("Logic Fps");
    fps_line_.setCurrentNum(0);
    fps_line_.setMaxNum(999999999);
    replay_speed_line_.setLineSize(25);
    replay_speed_line_.setLinePosition({675,900});
    replay_speed_line_.setLineText("Speed");
    replay_speed_line_.setCurrentNum(1.00);
    replay_speed_line_.setMaxNum(9999999);
    replay_speed_line2_.setTextSize(25);
    replay_speed_line2_.setTextPosition({815,900});
    replay_speed_line2_.setTextText("X");

    high_score_line_.setLinePosition({865,130});
    high_score_line_.setLineText("High Score");
    high_score_line_.setMaxNum(999999999);
    //std::cout <<app_.history_data_.high_score_<<std::endl;
    //std::cout <<app_.history_data_.cleared_<<std::endl;
    high_score_line_.setCurrentNum(app_.history_data_.high_score_);
    score_line_.setLinePosition({865,180});
    score_line_.setLineText("     Score");
    score_line_.setCurrentNum(0);
    score_line_.setMaxNum(999999999);
    power_line_.setLinePosition({865,400});
    power_line_.setLineText("     Power");
    power_line_.setCurrentNum(0);
    power_line_.setMaxNum(400);
    graze_line_.setLinePosition({865,450});
    graze_line_.setLineText("     Graze");
    graze_line_.setCurrentNum(0);
    graze_line_.setMaxNum(999999999);
    life_line_.setLinePosition({865,250});
    life_line_.setLineText("Player");
    life_line_.setMaxNum(8);
    life_line_.setCurrentNum(3);
    bomb_line_.setLinePosition({865,300});
    bomb_line_.setLineText("Spell");
    bomb_line_.setMaxNum(8);
    bomb_line_.setCurrentNum(3);
}

void GameState::set_gamewindow()
{
    for(int i=1;i<=window_list_size_;i++)
    {
        game_window_middle_list_.emplace_back(sf::Vector2u{770u,900u});
    }
    //初始化设置游戏小窗
    window_sprite_.setTexture(game_window_.getTexture());
    window_sprite_.setScale({1.f,-1.f});
    window_sprite_.setPosition({75,30+900});
    
    //origin_window_sprite_.setTexture(origin_window_.getTexture());
    //origin_window_sprite_.setScale({1.f,-1.f});
    //origin_window_sprite_.setPosition({0,960});
}

void GameState::bundle_resource()
{
    //行为对象资源绑定
    bulletmanager_.setResource(resource_.get());
    bulletfactory_.setResource(resource_.get());
    bulletfactory_.setYellowPage(yellowpage_.get());
    dropfactory_.set_Resourse(resource_.get());
    dropfactory_.set_YellowPage(yellowpage_.get());
    dropmanager_.set_resource(resource_.get());
    dropmanager_.set_yellowpage(yellowpage_.get());
    bombmanager_.set_Resource(resource_.get());
    bombfactory_.set_Resourse(resource_.get());
    bombfactory_.set_YellowPage(yellowpage_.get());
    collisionsystem_.set_resource(resource_.get());
    collisionsystem_.set_yellowpage(yellowpage_.get());
    scriptloader_.setResource(resource_.get());
    scriptloader_.setYellowPage(yellowpage_.get());
}

void GameState::set_player()
{
    //创建游戏对象并初始化
    player_=std::make_unique<Player>(app_.assets_resource_.playerTexture_,resource_.get());
    player_->setPosition({385,450});
    player_->setResource(resource_.get());
}

void GameState::set_behavior()
{
    enemy1_drop_=std::make_unique<ScoreDrop1>(resource_.get(),yellowpage_.get());
    enemy1_drop_->setDropConfig(DropType::Power,20);
    enemy1_move_=std::make_unique<MoveToRandom1>(resource_.get(),yellowpage_.get());
    enemy1_shoot_=std::make_unique<AimShoot1>(resource_.get(),yellowpage_.get()); 
    enemy2_drop_=std::make_unique<ScoreDrop1>(resource_.get(),yellowpage_.get());
    enemy2_drop_->setDropConfig(DropType::Power,20);
    enemy2_move_=std::make_unique<MoveToRandom1>(resource_.get(),yellowpage_.get());
    enemy2_shoot_=std::make_unique<AimShoot1>(resource_.get(),yellowpage_.get()); 
    spell1_move_=std::make_unique<MoveToRandom1>(resource_.get(),yellowpage_.get());
    spell1_shoot_=std::make_unique<AimShoot1>(resource_.get(),yellowpage_.get()); 
}

void GameState::set_entity()
{
    enemy1_=std::make_unique<Enemy>(app_.assets_resource_.enemyTexture_);
    enemy1_->setPosition({460,100});
    enemy1_->setHP(200);
    enemy1_->set_start_end(240,216000);
    enemy2_=std::make_unique<Enemy>(app_.assets_resource_.enemyTexture_);
    enemy2_->setPosition({460,100});
    enemy2_->setHP(200);
    enemy2_->set_start_end(240,216000);
    boss1_=std::make_unique<Boss>(app_.assets_resource_.playerTexture_,resource_.get());
    boss1_->setPosition({460,150});
    spell1_=std::make_unique<SpellPhase>(resource_.get(),yellowpage_.get(),360);
}

void GameState::set_phase()
{
    midphase1_=std::make_unique<MidPhase>(resource_.get(),yellowpage_.get(),600);
    voidphase1_=std::make_unique<VoidPhase>(resource_.get(),yellowpage_.get(),180);
    bossphase1_=std::make_unique<BossPhase>(resource_.get(),yellowpage_.get());
    voidphase2_=std::make_unique<VoidPhase>(resource_.get(),yellowpage_.get(),180);
}

void GameState::read_script()
{
    scriptloader_.loadPhase("lua_files/phases.lua");
}

void GameState::bundle_leader_menber()
{
    //****上级绑定下级****
    //敌人绑定行为
    //符卡绑定行为
    //Boss绑定符卡
    //游戏阶段绑定敌人/Boss
    //游戏阶段控制器绑定游戏阶段

    //****下级绑定上级****
    //行为绑定敌人/Boss
    //符卡绑定Boss
    
    /*
    //敌人与行为相互绑定
    enemy1_drop_->set_entity(enemy1_.get());
    enemy1_->addBehavior(std::move(enemy1_drop_));
    enemy1_move_->set_entity(enemy1_.get());
    enemy1_->addBehavior(std::move(enemy1_move_));
    enemy1_shoot_->set_entity(enemy1_.get());
    enemy1_->addBehavior(std::move(enemy1_shoot_));
    enemy2_drop_->set_entity(enemy2_.get());
    enemy2_->addBehavior(std::move(enemy2_drop_));
    enemy2_move_->set_entity(enemy2_.get());
    enemy2_->addBehavior(std::move(enemy2_move_));
    enemy2_shoot_->set_entity(enemy2_.get());
    enemy2_->addBehavior(std::move(enemy2_shoot_));

    //行为绑定Boss，符卡绑定行为，符卡绑定Boss，Boss绑定符卡
    spell1_move_->set_entity(boss1_.get());
    spell1_->addBehavior(std::move(spell1_move_));
    spell1_shoot_->set_entity(boss1_.get());
    spell1_->addBehavior(std::move(spell1_shoot_));
    spell1_->setBoss(boss1_.get());
    boss1_->add_phase(std::move(spell1_));
    
    //游戏阶段绑定敌人/Boss
    midphase1_->add_enemy(std::move(enemy1_));
    midphase1_->add_enemy(std::move(enemy2_));
    bossphase1_->setBoss(std::move(boss1_));

    //游戏阶段控制器绑定游戏阶段
    phasecontroller_.add_process(std::move(midphase1_));
    phasecontroller_.add_process(std::move(voidphase1_));
    phasecontroller_.add_process(std::move(bossphase1_));
    phasecontroller_.add_process(std::move(voidphase2_));
    */
}

void GameState::processEvent(sf::RenderWindow& window,const std::optional<sf::Event> event)
{
    event->visit
    (
        [this,&window](const auto event)
        {
            this->HandleEvent(window,event);
        }
    );
}

void GameState::update()
{
    app_.performance_.startWorktime(Clock_List::UPDATE_CLOCK);
    //curtain_.update();
    star_curtain1_.update();
    star_curtain2_.update();
    star_curtain3_.update();

    continue_check();

    input_update();

    player_->update();

    phasecontroller_.update();
    //std::cout<<"phase update"<<std::endl;

    batchmanager_.update();
    //std::cout<<"batch update"<<std::endl;
    bulletmanager_.update();//后续需要把清理子弹放到帧末统一处理，以不影响碰撞检测
    //std::cout<<"enemy update"<<std::endl;
    dropmanager_.update();
    //std::cout<<"drop update"<<std::endl;
    bombmanager_.update();
    //std::cout<<"bomb update"<<std::endl;
    effectmanager_.update();
    //std::cout<<"effect update"<<std::endl;
    
    handlecollision();
    //std::cout<<"collision update"<<std::endl;

    bulletmanager_.clear();
    //std::cout<<"bullet clear"<<std::endl;
    dropmanager_.clear_dead();
    //std::cout<<"enemy clear"<<std::endl;
    bombmanager_.clear_dead();
    //std::cout<<"bomb clear"<<std::endl;
    effectmanager_.clear_dead();
    //std::cout<<"effect clear"<<std::endl;
    batchmanager_.clear_empty();
    //std::cout<<"batch clear"<<std::endl;

    //fps_update();
    fps_monitor_.update();

    fps_line_.setCurrentNum(fps_monitor_.getFps());
    render_fps_line_.setCurrentNum(app_.display_fps_.getFps());
    bullet_line_.setCurrentNum(bulletlist_.size());
    effect_line_.setCurrentNum(effectlist_.size());
    life_line_.setCurrentNum(player_->getLifeNum());
    bomb_line_.setCurrentNum(player_->getBombNum());
    if((score_line_.getCurrentNum())>(high_score_line_.getCurrentNum()))
    {
        high_score_line_.setCurrentNum(score_line_.getCurrentNum());
    }

    if(!phasecontroller_.apply_change())
    {
        std::cout<<"Game Over"<<std::endl;
        SaveData data;
        if(player_->isContinued())
        {
            data.cleared_=app_.history_data_.cleared_;
        }
        else
        {
            data.cleared_=true;
        }
        data.high_score_=high_score_line_.getCurrentNum();
        app_.lua_.writeSave(data);
        app_.history_data_=app_.lua_.loadSave();
        app_.stack_.pushRequest(std::make_unique<EndState>(app_,*this));
    }

    clock_update();

    frame_++;

    app_.performance_.endWorktime(Clock_List::UPDATE_CLOCK);
}

void GameState::render(sf::RenderWindow& window)
{
    app_.performance_.startWorktime(Clock_List::RENDER_CLOCK1);
    game_window_.clear();
    for(int i=1;i<=interpolation_num_;i++)
    {
        int slot=(2*i*(window_list_size_+1)+(interpolation_num_+1))/(2*(interpolation_num_+1))-1;
        game_window_middle_list_[slot].clear();
    }
    origin_window_.clear();

    player_->drawtexture(game_window_);
    dropmanager_.render(game_window_);
    bulletmanager_.render(game_window_);
    bombmanager_.render(game_window_);
    effectmanager_.render(game_window_);
    phasecontroller_.render(game_window_);
    player_->drawMissShaders(game_window_);

    for(int i=1;i<=interpolation_num_;i++)
    {
        int slot=(2*i*(window_list_size_+1)+(interpolation_num_+1))/(2*(interpolation_num_+1))-1;

        player_->drawtexture_mid(game_window_middle_list_[slot],slot+1);
        dropmanager_.render_mid(game_window_middle_list_[slot],slot+1);
        bulletmanager_.render_mid(game_window_middle_list_[slot],slot+1);
        bombmanager_.render_mid(game_window_middle_list_[slot],slot+1);
        effectmanager_.render(game_window_middle_list_[slot]);
        phasecontroller_.render_mid(game_window_middle_list_[slot],slot+1);
        player_->drawMissShaders(game_window_middle_list_[slot]);
    }

    if(current_interpolation_)
    {
        render_mid(window);
    }
    else
    {
        app_.performance_.endWorktime(Clock_List::RENDER_CLOCK1);
        app_.performance_.startWorktime(Clock_List::DISPLAY_CLOCK1);
        app_.performance_.endWorktime(Clock_List::DISPLAY_CLOCK1);
    }

    app_.performance_.startWorktime(Clock_List::RENDER_CLOCK2);
    outline1_.drawwindow(window);
    outline1_.drawTexture(origin_window_);

    window_sprite_.setTexture(game_window_.getTexture());
    window.draw(window_sprite_);
    origin_window_.draw(window_sprite_);

    render_ui(window);

    app_.performance_.endWorktime(Clock_List::RENDER_CLOCK2);
}

void GameState::switchOnOperation()
{
    current_interpolation_=key_frame_interpolation_;
    if(key_frame_interpolation_)
    {
        
        //app_.window_.setFramerateLimit(120);
        app_.frame_limiter_.resetFPS(120.0);
        interpolation_num_=1;
    }
    else
    {
        //app_.window_.setFramerateLimit(60);
        app_.frame_limiter_.resetFPS(60.0);
    }
}

void GameState::switchOffOperation()
{
    current_interpolation_=false;
    interpolation_num_=0;
}

State_Type GameState::getStateType()
{
    return State_Type::GameState;
}

int GameState::getLife()
{
    return life_line_.getCurrentNum();
}

bool GameState::getReplayMode()
{
    return replay_mode_;
}

void GameState::setLife(int life)
{
    player_->setLifeNum(life);
}

void GameState::setScore(int score)
{
    score_line_.setCurrentNum(score);
}

bool GameState::isContinued()
{
    return player_->isContinued();
}

void GameState::render_mid(sf::RenderWindow& window)
{
    app_.performance_.endWorktime(Clock_List::RENDER_CLOCK1);
    app_.performance_.startWorktime(Clock_List::DISPLAY_CLOCK1);

    for(int i=1;i<=interpolation_num_;i++)
    {
        outline1_.drawwindow(window);
        outline1_.drawTexture(origin_window_);

        int slot=(2*i*(window_list_size_+1)+(interpolation_num_+1))/(2*(interpolation_num_+1))-1;
        //slot=std::clamp(slot,0,window_list_size_-1);
        window_sprite_.setTexture(game_window_middle_list_[slot].getTexture());
        window.draw(window_sprite_);
        origin_window_.draw(window_sprite_);

        render_ui(window);

        window.display();
        app_.display_fps_.update();
        app_.frame_limiter_.wait();
        window.clear();
    }
    app_.performance_.endWorktime(Clock_List::DISPLAY_CLOCK1);
}

void GameState::render_ui(sf::RenderWindow& window)
{
    difficulty_.DrawText(window);
    difficulty_.DrawText(origin_window_);

    high_score_line_.render(window);
    high_score_line_.render(origin_window_);
    score_line_.render(window);
    score_line_.render(origin_window_);
    power_line_.render(window);
    power_line_.render(origin_window_);
    graze_line_.render(window);
    graze_line_.render(origin_window_);

    bullet_line_.render(window);
    bullet_line_.render(origin_window_);
    effect_line_.render(window);
    effect_line_.render(origin_window_);
    render_fps_line_.render(window);
    render_fps_line_.render(origin_window_);
    fps_line_.render(window);
    fps_line_.render(origin_window_);
    if(replay_mode_)
    {
        replay_speed_line_.render(window);
        replay_speed_line_.render(origin_window_);
        replay_speed_line2_.DrawText(window);
        replay_speed_line2_.DrawText(origin_window_);
    }

    life_line_.render(window);
    life_line_.render(origin_window_);
    bomb_line_.render(window);
    bomb_line_.render(origin_window_);

    //curtain_.render(window);
    star_curtain3_.setTexture(origin_window_.getTexture());
    
    star_curtain3_.render(window);
    star_curtain2_.render(window);
    star_curtain1_.render(window);
}

void GameState::input_update()
{
    if(replay_mode_)
    {
        //std::cout<<replay_.size()<<std::endl;
        keys_=replay_[frame_].keys_;
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl))
        {
            replay_speed_line_.setCurrentNum(2.00);
            if(key_frame_interpolation_)
            {
                current_interpolation_=false;
                interpolation_num_=0;
            }
            else
            {
                //app_.window_.setFramerateLimit(120);
                app_.frame_limiter_.resetFPS(120.0);
            }
        }
        else
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
        {
            replay_speed_line_.setCurrentNum(0.25);
            if(key_frame_interpolation_)
            {
                //app_.window_.setFramerateLimit(60);
                //app_.frame_limiter_.resetFPS(60.0);
                interpolation_num_=7;
            }
            else
            {
                //app_.window_.setFramerateLimit(15);
                app_.frame_limiter_.resetFPS(15.0);
            }
        }
        else
        {
            replay_speed_line_.setCurrentNum(1.00);
            if(key_frame_interpolation_)
            {
                current_interpolation_=true;
                interpolation_num_=1;
                //app_.window_.setFramerateLimit(120);
            }
            else
            {
                //app_.window_.setFramerateLimit(60);
                app_.frame_limiter_.resetFPS(60.0);
            }
        }


        if(frame_>=frame_limit_-1)
        {
            app_.stack_.pushRequest(std::make_unique<EndState>(app_,*this));
        }
    }
    else
    {
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
        {
            keys_.key_Up_=true;
        }
        else
        {
            keys_.key_Up_=false;
        }

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
        {
            keys_.key_Down_=true;
        }
        else
        {
            keys_.key_Down_=false;
        }

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        {
            keys_.key_Left_=true;
        }
        else
        {
            keys_.key_Left_=false;
        }

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        {
            keys_.key_Right_=true;
        }
        else
        {
            keys_.key_Right_=false;
        }

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
        {
            keys_.key_LShift_=true;
        }
        else
        {
            keys_.key_LShift_=false;
        }

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
        {
            keys_.key_Z_=true;
        }
        else
        {
            keys_.key_Z_=false;
        }

        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::X))
        {
            keys_.key_X_=true;
        }
        else
        {
            keys_.key_X_=false;
        }

        FrameInformation frameinformation;
        frameinformation.current_frame_=frame_;
        frameinformation.keys_=keys_;
        
        replay_.emplace_back(frameinformation);
    }
}

/*
void GameState::fps_update()
{
    float dt=clock_.restart().asSeconds();
    elapsed_+=dt;
    frame_count_++;

    if(elapsed_>=1)
    {
        fps_=frame_count_/elapsed_;
        
        
        if(current_interpolation_)
        {
            fps_=fps_*(interpolation_num_+1);
        }
            

        frame_count_=0;
        elapsed_=0;
    }
}
    */


void GameState::clock_update()
{
    player_->clock_count();
}

void GameState::continue_check()
{
    if((player_->getLifeNum())==(-1))
    {
        app_.stack_.pushRequest(std::make_unique<EndState>(app_,*this));
        player_->setContinued(true);

        SaveData data;
        if(player_->isContinued())
        {
            data.cleared_=app_.history_data_.cleared_;
        }
        else
        {
            data.cleared_=true;
        }
        data.high_score_=high_score_line_.getCurrentNum();
        app_.lua_.writeSave(data);
        app_.history_data_=app_.lua_.loadSave();
    }
}

void GameState::handlecollision()
{
    bombmanager_.ProcessCollision();
    resource_->collisionsystem_.ProcessCollision(yellowpage_->player_);
    phasecontroller_.ProcessCollision();
}

bool GameState::saveReplay(const std::string& path,const std::string& name)
{
    //检查replay长度是否超出uint32的大小（（bushi这是录了多久
    if(replay_.size()>std::numeric_limits<std::uint32_t>::max())
    {
        std::cout<<"Replay is too long, Fail to Save Replay!!!!"<<std::endl;
        return false;
    }

    std::ofstream file(path,std::ios::binary|std::ios::trunc);

    //确保文件打开而且可读写
    if(!file)
    {
        std::cout<<"Fail to Open Replay File"<<std::endl;
        return false;
    }

    //写入replay文件校验标志
    constexpr char lable[]={'5','2','6','1','6'};
    file.write(lable,sizeof(lable));

    //写入本次replay名字
    //name.resize(static_cast<std::size_t>(10),' ');
    file.write(name.data(),static_cast<std::streamsize>(name.size()));

    //写入种子
    if(!writeU32(file,seed_))
    {
        std::cout<<"Fail to Write Seed"<<std::endl;
        return false;
    }

    //写入总帧数
    std::uint32_t total_frame=static_cast<std::uint32_t>(replay_.size());
    if(!writeU32(file,total_frame))
    {
        std::cout<<"Fail to Write Total Frames"<<std::endl;
        return false;
    }

    //写入每帧信息
    for (auto it=replay_.begin();it!=replay_.end();++it)
    {
        const std::uint8_t bits=encodeInput(it->keys_);

        file.put(static_cast<char>(bits));

        if (!file)
        {
            std::cout<<"writing replay break!!!"<<std::endl;
            return false;
        }
    }

    return true;
}

bool GameState::loadReplay(const std::string& path)
{
    std::ifstream file(path,std::ios::binary);

    //保证文件打开
    if(!file)
    {
        std::cout<<"Fail to Open Replay File"<<std::endl;
        return false;
    }

    //确认文件校验标
    char lable[5];
    file.read(lable,sizeof(lable));

    char wanted_lable[]={'5','2','6','1','6'};

    if
    (
        lable[0]!=wanted_lable[0]||
        lable[1]!=wanted_lable[1]||
        lable[2]!=wanted_lable[2]||
        lable[3]!=wanted_lable[3]||
        lable[4]!=wanted_lable[4]
    )
    {
        std::cout<<"Replay Lable Wrong!!!"<<std::endl;
        //std::cout<<"the Wrong Lable is "
        //<<lable[0]<<lable[1]<<lable[2]<<lable[3]<<lable[4]
        //<<", Which Should be 52616!"<<std::endl;
        return false;
    }

    //读取存档名（其实用不上）
    std::string name;
    file.read(name.data(),10);

    //读取随机数种子
    std::uint32_t seed;
    if(!readU32(file,seed))
    {
        std::cout<<"Fail to Read Seed"<<std::endl;
        return false;
    }

    //读取总帧数
    std::uint32_t frame_limit;
    if(!readU32(file,frame_limit))
    {
        std::cout<<"Fail to Read Total Frames"<<std::endl;
        return false;
    }
    if(frame_limit>(static_cast<std::uint32_t>(216000)))
    {
        std::cout<<"Replay Loading Ends for Abnormal Total Frames"<<std::endl;
        return false;
    }

    //replay总帧数验证
    const std::streampos dataStart=file.tellg();

    if (dataStart == std::streampos(-1))
    {
        std::cout<<"Broken Replay1, Replay Frame Start Area Abnormal!!"<<std::endl;
        return false;
    }

    file.seekg(0, std::ios::end);

    if (!file)
        return false;

    const std::streampos fileEnd = file.tellg();

    if ((fileEnd == std::streampos(-1))||(fileEnd < dataStart))
    {
        std::cout<<"Broken Replay2, Replay Frame End Area Abnormal!!"<<std::endl;
        return false;
    }

    const std::uint64_t remaining=static_cast<std::uint64_t>(fileEnd - dataStart);
    if (remaining!=frame_limit)
    {
        std::cout<<"Broken Replay3, Replay Length Abnormal!!"<<std::endl;
        return false;
    }

    file.seekg(dataStart);

    //读取每帧
    std::vector<uint8_t> replay_bits;
    replay_bits.reserve(frame_limit);

    for (std::uint32_t i=1;i<=frame_limit;++i)
    {
        const auto ch = file.get();

        if (ch == std::char_traits<char>::eof())
        {
            std::cout<<"Broken Replay4"<<std::endl;
            std::cout<<"frame num "<<i<<std::endl;
            return false;
        }

        const uint8_t bits = static_cast<std::uint8_t>(
            static_cast<unsigned char>(ch)
        );

        // 当前格式只允许使用低 7 位。
        if ((bits & 0x80u) != 0)
        {
            std::cout<<"Broken Replay5, A Frame Abnormal"<<std::endl;
            return false;
        }

        replay_bits.push_back(bits);
    }

    std::vector<FrameInformation> replay;
    replay.reserve(frame_limit);
    for(auto it=replay_bits.begin();it!=replay_bits.end();++it)
    {
        FrameInformation information;
        information.keys_=decodeInput((*it));
        replay.push_back(information);
    }

    // 全部读取成功后再更新目标对象。
    replay_=std::move(replay);
    seed_=resetSeed(seed);
    frame_limit_=frame_limit;

    return true;
}

void GameState::HandleEvent(sf::RenderWindow& window,const sf::Event::Closed)
{
    window.close();
    std::cout<<"window closed";
}

void GameState::HandleEvent(sf::RenderWindow& window,const sf::Event::Resized&)
{
    app_.applyLetterBox();
    app_.window_.setView(app_.gameview_);
}

void GameState::HandleEvent(sf::RenderWindow& window,const sf::Event::KeyPressed& key)
{
    if(key.code==sf::Keyboard::Key::Escape)
    {
        std::cout<<"Game Pause"<<std::endl;
        app_.stack_.pushRequest(std::make_unique<PauseState>(app_,this));
    }
}