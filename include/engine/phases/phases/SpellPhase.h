#pragma once
#include "engine/phases/basicphases/TimePhase.h"
#include "sdk/tools/Clock.h"
#include "engine/behaviors/Behavior.h"
#include "engine/overlays/overlays/TextOverlay.h"
#include "engine/packages/EffectConfig.h"
#include "engine/ui/NumLine1.h"
#include "engine/ui/NumLine1_1.h"

class Player;
class Boss;

class SpellPhase:public TimePhase
{
protected:
    Boss* boss_;
    Clock moveclock_;
    Clock shootclock_;
    sf::Vector2f nextposition_;
    std::vector<std::unique_ptr<Behavior>> behaviorlist_;
    sf::RectangleShape HPline_;
    float fullHP_;
    float HP_;
    bool voidspell_;
    bool spellcard_;
    TextOverlay spellname_;
    OverlayConfig overlayconfig_;
    NumLine1 timer_;
    NumLine1_1 spellnum_;

public:
    SpellPhase(Resource* resource,YellowPage* yellowpage,int target_frame);
    void update() override;
    void render(sf::RenderWindow& window) override;
    void render(sf::RenderTexture& texture) override;
    void render_mid(sf::RenderTexture& texture,int num) override;
    void addBehavior(std::unique_ptr<Behavior> behavior);
    void setHP(float HP);
    bool isDead() const;
    void setSpellCard(bool spellcard);
    void be_damage(float damage) override;
    void ProcessCollision() override;
    void setBoss(Boss* boss);
    void setVoidSpell(bool isvoid);
    void setTextName(const std::string text);
    void setTextPosition(sf::Vector2f position);
    void setBossName_SpellNum(const std::string text,int num);
    sf::Vector2f get_targetposition_for_LeiTan(AimMove2* move) override;
    sf::Vector2f get_closest_target(sf::Vector2f position);
};