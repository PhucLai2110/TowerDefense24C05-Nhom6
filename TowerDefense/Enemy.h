#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class cenemy {
private:
    float speed;
    float health;
    float maxHealth;
    sf::Texture texture;
    sf::Sprite sprite;

    sf::Texture heartTextures[6];   // Mỗi hình trái tim cho 1 mức HP
    sf::Sprite heartSprite;

    std::vector<sf::Vector2f> path;
    int currentTarget = 0;

    // Animation
    int frameCount = 4;             // Số frame trong sprite sheet
    int currentFrame = 0;
    float frameDuration = 0.1f;     // 100ms mỗi frame
    float frameTimer = 0.0f;
    sf::Vector2i frameSize = { 64, 64 }; // Kích thước 1 frame

    float progress = 0.f;
    bool spawned = false;
public:
    cenemy(float hp, float spd, float maxHP);
    bool loadTexture(const std::string& filename, int size, int frame);
    bool loadPathFromFile(const std::string& filename);
    bool loadHeartTextures(const std::vector<std::string>& filenames);
    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    void setScale(float x, float y);
    bool isDead() const;
    sf::Vector2f getPosition() const;
    void takeDamage(int damage);
    bool isFinished() const;

    int getPathIndex() const; // Lấy chỉ số điểm trên đường đi
    float getProgress() const; // Lấy tiến độ di chuyển giữa hai điểm
    float getHealth() const;  // Lấy máu hiện tại
    int getSpeed() const;
    bool isSpawned() const;   // Kiểm tra enemy đã spawn chưa
    void setPathIndex(int index); // Đặt chỉ số điểm trên đường đi
    void setProgress(float progress); // Đặt tiến độ di chuyển
    void setHealth(float health); // Đặt máu
    void setSpawned(bool spawned);
    float getMaxHealth() const;

    sf::FloatRect getBounds() const;

};


