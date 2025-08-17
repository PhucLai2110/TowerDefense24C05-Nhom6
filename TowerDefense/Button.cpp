#include "Button.h"

Button::Button() {}

bool Button::loadFromFile(const std::string& path, const sf::Vector2f& position) {
    if (!texture.loadFromFile(path))
        return false;
    sprite.setTexture(texture);
    sprite.setPosition(position);
    return true;
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

void Button::setColor(const sf::Color& color) {
    sprite.setColor(color);  
}

