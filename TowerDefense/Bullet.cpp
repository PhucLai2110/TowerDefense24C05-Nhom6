#include "Bullet.h"

sf::Texture cBullet::sharedTexture;

bool cBullet::loadSharedTexture() {
    return sharedTexture.loadFromFile("img\\bulletimage.png");
}

cBullet::cBullet(sf::Vector2f startPos, sf::Vector2f targetPos, int dmg, float spd)
    : damage(dmg), speed(spd), active(true), startPosition(startPos) {

    sprite.setTexture(sharedTexture);
    sprite.setPosition(startPos);
    sprite.setScale(0.5f, 0.5f); // Thu nhỏ đạn

    // Tính vận tốc theo hướng
    sf::Vector2f direction = targetPos - startPos;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    velocity = (length != 0) ? direction / length : sf::Vector2f(0.f, 0.f);
}

bool cBullet::update(float deltaTime,const std::vector<cenemy*>& enemies) {
    if (!active) return false;

    // Di chuyển đạn
    sf::Vector2f movement = velocity * speed * deltaTime;
    sprite.move(movement);

    // Kiểm tra va chạm với enemy
    for (auto* enemy : enemies) {
        if (!enemy->isDead() && sprite.getGlobalBounds().intersects(enemy->getBounds())) {
            enemy->takeDamage(damage);
            deactivate();
            return true;
        }
    }

    return false;
}

void cBullet::draw(sf::RenderWindow& window) {
    if (active) {
        window.draw(sprite);
    }
}

bool cBullet::isActive() const {
    return active;
}

void cBullet::deactivate() {
    active = false;
}

sf::FloatRect cBullet::getBounds() const {
    return sprite.getGlobalBounds();
}

int cBullet::getDamage() const {
    return damage;
}
