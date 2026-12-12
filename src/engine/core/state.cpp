#include "engine/core/state.h"
#include "engine/core/Application.h"
#include <iostream>

State::State(Application &app):
    app_(app),font_(app.assets_resource_.mainFont_)
{
    ;
}

void State::switchOnOperation()
{
    //app_.window_.setFramerateLimit(60);
    app_.frame_limiter_.resetFPS(60.0);
}

void State::switchOffOperation()
{
    ;
}