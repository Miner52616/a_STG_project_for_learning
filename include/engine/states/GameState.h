#pragma once
#include "engine/core/state.h"
#include "sdk/tools/Clock.h"
#include "engine/ui/Frame.h"
#include "engine/ui/NumLine1_1.h"
#include "engine/ui/NumLine1.h"
#include "engine/ui/NumLine2.h"
#include "engine/ui/Text.h"
#include "engine/overlays/overlays/Curtain1.h"
#include "engine/overlays/overlays/texturecurtains/StarCurtain.h"
#include "engine/packages/Resource.h"
#include "engine/packages/YellowPage.h"
#include "engine/packages/FrameInformation.h"
#include "engine/packages/Keys.h"
#include "engine/entities/Player.h"
#include "engine/entities/Enemy.h"
#include "engine/entities/Boss.h"
#include "engine/entities/Bullet.h"
#include "engine/entities/Drop.h"
#include "engine/entities/Bomb.h"
#include "engine/effects/Effect.h"
#include "engine/phases/phases/MidPhase.h"
#include "engine/phases/phases/VoidPhase.h"
#include "engine/phases/phases/BossPhase.h"
#include "engine/phases/phases/SpellPhase.h"
#include "engine/enemies/Enemy1.h"
#include "engine/behaviors/behaviors/AimShoot.h"
#include "engine/behaviors/behaviors/MoveToRandom1.h"
#include "engine/behaviors/behaviors/ScoreDrop1.h"
#include "engine/manager/EnemyManager.h"
#include "engine/manager/BatchManager.h"
#include "engine/manager/BulletManager.h"
#include "engine/manager/BulletFactory.h"
#include "engine/manager/DropManager.h"
#include "engine/manager/DropFactory.h"
#include "engine/manager/BombManager.h"
#include "engine/manager/BombFactory.h"
#include "engine/manager/EffectManager.h"
#include "engine/manager/EffectFactory.h"
#include "engine/manager/BatchManager.h"
#include "engine/manager/BatchFactory.h"
#include "engine/manager/PhaseController.h"
#include "engine/manager/CollisionSystem.h"
#include "engine/manager/ScriptLoader.h"
#include "engine/mathematics/FPS_Monitor.h"
#include "sdk/ContentAPI.h"

class GameState:public State
{
//debug状态及设置配置
private:
    bool key_frame_interpolation_;
//自身状态
private:
    bool current_interpolation_;
    int interpolation_num_;
    bool replay_mode_=false;
    std::string path_=" ";

private:
    long long int frame_;
    unsigned int frame_limit_;//用于回放时限制运行总帧数，正常游玩时此变量不使用
    long long int high_score_;
    long long int score_;

    FPS_Monitor fps_monitor_;
    //sf::Clock clock_;
    //float elapsed_=0;
    //int frame_count_=0;
    //float fps_=0;

    Frame outline1_;
    Text difficulty_;
    NumLine1 high_score_line_;
    NumLine1 score_line_;
    NumLine1 power_line_;
    NumLine1 graze_line_;
    NumLine1 bullet_line_;
    NumLine1 effect_line_;
    NumLine2 fps_line_;
    NumLine2 render_fps_line_;
    NumLine2 replay_speed_line_;//此UI只在回放时启用
    Text replay_speed_line2_;//此UI只在回放时启用
    NumLine1_1 life_line_;
    NumLine1_1 bomb_line_;

    //sf::RenderTexture game_window_middle_{{770u,900u}};
    int window_list_size_=7;
    std::vector<sf::RenderTexture> game_window_middle_list_;
    sf::RenderTexture game_window_{{770u,900u}};
    sf::RenderTexture origin_window_{{1280u,960u}};
    sf::Sprite window_sprite_;
    //sf::Sprite origin_window_sprite_;

    //Curtain1 curtain_;
    StarCurtain star_curtain1_;
    StarCurtain star_curtain2_;
    StarCurtain star_curtain3_;

    std::vector<Bullet*> bulletlist_;
    std::vector<std::unique_ptr<Batch>> batchlist_;
    std::vector<std::unique_ptr<Drop>> droplist_;
    std::vector<std::unique_ptr<Bomb>> bomblist_;
    std::vector<Effect*> effectlist_;
    std::vector<std::unique_ptr<Overlay>> overlaylist_;
    std::vector<std::unique_ptr<Phase>> phaselist_;

    BulletFactory bulletfactory_;
    DropFactory dropfactory_;
    BombFactory bombfactory_;
    EffectFactory effectfactory_;
    BatchFactory batchfactory_;

    BulletManager bulletmanager_;
    BatchManager batchmanager_;
    DropManager dropmanager_;
    BombManager bombmanager_;
    EffectManager effectmanager_;
    CollisionSystem collisionsystem_;
    PhaseController phasecontroller_;
    ScriptLoader scriptloader_;

    std::vector<FrameInformation> replay_;

    std::unique_ptr<Player> player_;
    std::unique_ptr<Enemy> enemy1_;
    std::unique_ptr<Enemy> enemy2_;
    std::unique_ptr<Boss> boss1_;
    std::unique_ptr<SpellPhase> spell1_;

    std::unique_ptr<ScoreDrop1> enemy1_drop_;
    std::unique_ptr<AimShoot1> enemy1_shoot_;
    std::unique_ptr<MoveToRandom1> enemy1_move_;
    std::unique_ptr<ScoreDrop1> enemy2_drop_;
    std::unique_ptr<AimShoot1> enemy2_shoot_;
    std::unique_ptr<MoveToRandom1> enemy2_move_;
    std::unique_ptr<AimShoot1> spell1_shoot_;
    std::unique_ptr<MoveToRandom1> spell1_move_;

    std::unique_ptr<MidPhase> midphase1_;
    std::unique_ptr<VoidPhase> voidphase1_;
    std::unique_ptr<BossPhase> bossphase1_;
    std::unique_ptr<VoidPhase> voidphase2_;

    Keys keys_;
    unsigned int seed_;

    std::unique_ptr<Resource> resource_;
    std::unique_ptr<YellowPage> yellowpage_;

    EngineRegisterAPI engine_register_api_;

public:
    void processEvent(sf::RenderWindow& window,const std::optional<sf::Event> event) override;  //处理被分发到的事件
    void update() override;  //统一更新属性
    void render(sf::RenderWindow& window) override;  //统一渲染至屏幕
    void switchOnOperation() override;  //切换操作，页面切换时调用
    void switchOffOperation() override;
    State_Type getStateType() override;
    int getLife();
    bool getReplayMode();
    void setLife(int life);
    void setScore(int score);
    bool isContinued();

public:
    GameState(Application &app,std::string path=" ");  //初始化起始帧，初始化资源引用，初始化实体设置
    ~GameState();
    bool saveReplay(const std::string& path,const std::string& name);

protected:
    void set_application();
    void set_ui();
    void set_gamewindow();
    void bundle_resource();
    void set_player();
    void set_behavior();
    void set_entity();
    void set_phase();
    void read_script();
    void bundle_leader_menber();

    bool loadReplay(const std::string& path);

    void render_mid(sf::RenderWindow& window);
    void render_ui(sf::RenderWindow& window);
    void input_update();
    //void fps_update();
    void clock_update();
    void continue_check();
    void handlecollision();
    void HandleEvent(sf::RenderWindow& window,const sf::Event::Closed);  //处理“关闭窗口”事件
    void HandleEvent(sf::RenderWindow& window,const sf::Event::Resized&);  //拉伸窗口时保证宽高比一致
    void HandleEvent(sf::RenderWindow& window,const sf::Event::KeyPressed& key);//处理“按钮按下”（单点）事件
    void HandleEvent(sf::RenderWindow& window,auto){};  //其它无反应事件
};