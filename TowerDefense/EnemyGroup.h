#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Enemy.h"
#include <string>

class cEnemyGroup {
private:
    std::vector<cenemy> enemies;
    float maxHP;
    float spawnDelay = 1.0f;         // thời gian delay giữa các enemy (giây)
    float spawnTimer = 0.0f;         // đếm thời gian
    int nextSpawnIndex = 0;          // enemy kế tiếp để spawn
    int totalEnemies = 0;  // tổng số lượng enemy cần spawn
    float startDelay = 0.f;       // Thời gian trì hoãn trước khi bắt đầu spawn
    float startTimer = 0.f;       // Đồng hồ đếm thời gian chờ
    bool started = false;         // Đã bắt đầu spawn chưa
    std::string texturePath; // Lưu đường dẫn texture
    int frameSize = 0; // Kích thước frame
    int frameCount = 0; // Số frame
    sf::Vector2f scale = { 1.f, 1.f };

public:
    cEnemyGroup(int count, float hp, float speed, float maxHP = -1.f);

    bool loadTextureForAll(const std::string& filename, int size, int frame);
    bool loadPathForAll(const std::string& pathFile);

    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    void setScaleForAll(float x, float y);
    void setSpawnDelay(float delay);
    void setStartDelay(float delay);
    std::vector<cenemy*> getAliveEnemies();
    std::vector<cenemy*>& getAllEnemies();
    bool hasAnyReachedEnd() const;

    bool allEnemiesSpawned() const;
    bool areAllEnemiesDead() const;
    int getRemainingEnemyCount();

    void addEnemy(cenemy* enemy); 
    void setRemainingEnemyCount(int count); 
    std::string getTexturePath() const; 
    int getFrameSize() const; 
    int getFrameCount() const;
    sf::Vector2f getScale() const; 
    float getHealth() const;  // Lấy máu hiện tại
    int getSpeed() const;
};