#pragma once
#include <SFML/Graphics.hpp>
#include "sdk/tools/Clock.h"
#include "engine/packages/Resource.h"
#include "engine/packages/YellowPage.h"

class Behavior
{
protected:
    Resource* resource_;
    YellowPage* yellowpage_;
    Clock clock_;

public:
    Behavior();
    Behavior(Resource* resource,YellowPage* yellowpage);
    Behavior(Resource* resource,YellowPage* yellowpage,long long int target_frame);
    virtual void update()=0;
    void set_target(long long int target_frame);
    void set_resource(Resource* resource);
    void set_YellowPage(YellowPage *yellowpage);
};