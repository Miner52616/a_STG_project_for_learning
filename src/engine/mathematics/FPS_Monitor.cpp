#include "engine/mathematics/FPS_Monitor.h"

FPS_Monitor::FPS_Monitor():
    elapsed_(0.0),frame_count_(0),fps_(0.0)
{
    ;
}

void FPS_Monitor::update()
{
    float dt=clock_.restart().asSeconds();
    elapsed_+=dt;
    frame_count_++;

    if(elapsed_>=1)
    {
        fps_=frame_count_/elapsed_;

        frame_count_=0;
        elapsed_=0;
    }
}

float FPS_Monitor::getFps()
{
    return fps_;
}