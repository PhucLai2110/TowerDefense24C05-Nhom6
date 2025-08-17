#pragma once

#include <SFML/Graphics.hpp>
#include "Enemy.h"
#include <iostream>
#include <cmath>

class cBullet {
private:
    sf::Sprite sprite;
    static sf::Texture sharedTexture;
    sf::Vector2f velocity;
    float speed;
    int damage;
    bool active;
    sf::Vector2f startPosition;

public:
    cBullet(sf::Vector2f startPos, sf::Vector2f targetPos, int dmg, float spd = 500.f);

    static bool loadSharedTexture();

    // Cập nhật vị trí đạn và kiểm tra va chạm với enemy
    bool update(float deltaTime, const std::vector<cenemy*>& enemies);

    void draw(sf::RenderWindow& window);
    bool isActive() const;
    void deactivate();
    sf::FloatRect getBounds() const;
    int getDamage() const;
};
