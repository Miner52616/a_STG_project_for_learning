#pragma once
#include "engine/entities/Drop.h"
#include "engine/packages/DropConfig.h"
#include "engine/packages/Resource.h"
#include "engine/manager/DropFactory.h"

class DropManager
{
private:
    Resource* resource_;
    YellowPage* yellowpage_;
    std::vector<std::unique_ptr<Drop>> &droplist_;
    DropFactory &dropfactory_;

public:
    DropManager(std::vector<std::unique_ptr<Drop>> &droplist,DropFactory &dropfactory);
    void add_process(DropConfig* dropconfig);
    void set_resource(Resource* resource);
    void set_yellowpage(YellowPage* yellowpage);
    void update();
    void clear_dead();
    void render(sf::RenderTexture& texture);
    void render_mid(sf::RenderTexture& texture,int num);
};