#include "engine/ui/Text.h"
#include <iostream>


//    font_("abc.ttf"),text_(font_)
Text::Text(const sf::Font& font):
    font_(font),text_(font_)
{
    
//    text_.setFont(font_);
//    text_.setString("input");
//    text_.setCharacterSize(50);
    text_.setFillColor(sf::Color::White);
    text_.setOrigin(text_.getGlobalBounds().getCenter());
}

void Text::setTextText(const std::string text)
{
    
    text_.setString(sf::String::fromUtf8(text.begin(),text.end()));
}

void Text::setTextPosition(sf::Vector2f position)
{
    text_.setPosition(position);
}

void Text::setTextColor(sf::Color color)
{
    text_.setFillColor(color);
}

void Text::changeOrigin(bool change)
{
    if(change)
    {
        text_.setOrigin({text_.getLocalBounds().position.x+text_.getLocalBounds().size.x,text_.getLocalBounds().position.y});
    }
    else
    {
        text_.setOrigin({text_.getLocalBounds().position.x,text_.getLocalBounds().position.y});
    }
}

void Text::setOriginCenter()
{
    text_.setOrigin(text_.getLocalBounds().getCenter());
}

void Text::setTextSize(int size)
{
    text_.setCharacterSize(size);
}


sf::Vector2f Text::getPosition()
{
    return text_.getPosition();
}

void Text::DrawText(sf::RenderWindow& window)
{
    window.draw(text_);
}

void Text::DrawText(sf::RenderTexture& texture)
{
    texture.draw(text_);
}