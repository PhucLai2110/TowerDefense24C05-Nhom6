#pragma once
#include <SFML/Graphics.hpp>

class Button {
private:
    sf::Sprite sprite;
    sf::Texture texture;

public:
    Button();
    bool loadFromFile(const std::string& path, const sf::Vector2f& position);
    void draw(sf::RenderWindow& window);
    void setColor(const sf::Color& color);
};

