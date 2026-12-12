#pragma once
#include <SFML/Graphics.hpp>

class FPS_Monitor
{
private:
    sf::Clock clock_;
    float elapsed_;
    int frame_count_;
    float fps_;

public:
    FPS_Monitor();
    void update();
    float getFps();
};