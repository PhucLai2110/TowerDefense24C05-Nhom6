#include "EnemyGroup.h"
#include <fstream>

cEnemyGroup::cEnemyGroup(int count, float hp, float speed, float maxHP)
{
    this->maxHP = (maxHP <= 0) ? hp : maxHP;
    totalEnemies = count;
    enemies.reserve(count);

    for (int i = 0; i < count; ++i) {
        enemies.emplace_back(hp, speed, this->maxHP);
    }
}

bool cEnemyGroup::loadTextureForAll(const std::string& filename, int size, int frame) {
    texturePath = filename; // Lưu texture path
    frameSize = size;
    frameCount = frame;
    std::vector<std::string> heartFiles = {
        "img\\blood\\1tim.png", "img\\blood\\2tim.png",
        "img\\blood\\3tim.png", "img\\blood\\4tim.png", "img\\blood\\5tim.png"
    };
    for (auto& e : enemies) {
        if (!e.loadTexture(filename, size, frame)) return false;
        if (!e.loadHeartTextures(heartFiles)) return false;
    }
    return true;
}

bool cEnemyGroup::loadPathForAll(const std::string& pathFile) {
    for (auto& e : enemies) {
        if (!e.loadPathFromFile(pathFile)) return false;
    }
    return true;
}

void cEnemyGroup::setScaleForAll(float x, float y) {
    scale = {x, y}; // Lưu scale
    for (auto& enemy : enemies) {
        enemy.setScale(x, y);
    }
}

void cEnemyGroup::setSpawnDelay(float delay) {
    spawnDelay = delay;
}

void cEnemyGroup::setStartDelay(float delay) {
    startDelay = delay;
    startTimer = 0.f;
    started = false;
}

void cEnemyGroup::update(float deltaTime) {
    if (!started) {
        startTimer += deltaTime;
        if (startTimer >= startDelay) {
            started = true;
            startTimer = startDelay; // Giữ không vượt quá
        } else {
            return;
        }
    }
    if (nextSpawnIndex < totalEnemies) {
        spawnTimer += deltaTime;
        if (spawnTimer >= spawnDelay && nextSpawnIndex < enemies.size()) {
            enemies[nextSpawnIndex].setSpawned(true);
            spawnTimer = 0.f;
            ++nextSpawnIndex;
        }
    }
    for (int i = 0; i < nextSpawnIndex; ++i) {
        if (!enemies[i].isDead()) {
            enemies[i].update(deltaTime);
        }
    }
}

void cEnemyGroup::draw(sf::RenderWindow& window) {
    for (int i = 0; i < nextSpawnIndex; ++i) {
        if (!enemies[i].isDead()) {
            enemies[i].draw(window);
        }
    }
}

std::vector<cenemy*> cEnemyGroup::getAliveEnemies() {
    std::vector<cenemy*> alive;
    for (auto& enemy : enemies) {
        if (enemy.isSpawned() && !enemy.isDead()) {
            alive.push_back(&enemy);
        }
    }
    return alive;
}

std::vector<cenemy*>& cEnemyGroup::getAllEnemies() {
    static std::vector<cenemy*> refs;
    refs.clear();
    for (auto& e : enemies) {
        refs.push_back(&e);
    }
    return refs;
}

bool cEnemyGroup::hasAnyReachedEnd() const {
    for (const auto& e : enemies) {
        if (e.isSpawned() && !e.isDead() && e.isFinished()) {
            return true;
        }
    }
    return false;
}

bool cEnemyGroup::allEnemiesSpawned() const {
    return nextSpawnIndex >= totalEnemies;
}

bool cEnemyGroup::areAllEnemiesDead() const {
    for (const auto& e : enemies) {
        if (e.isSpawned() && !e.isDead()) {
            return false;
        }
    }
    return true;
}

int cEnemyGroup::getRemainingEnemyCount() {
    int count = totalEnemies - nextSpawnIndex + getAliveEnemies().size();
    return count;
}

void cEnemyGroup::addEnemy(cenemy* enemy) {
    enemies.push_back(*enemy);
    totalEnemies++;
    delete enemy; // Giải phóng con trỏ
}

void cEnemyGroup::setRemainingEnemyCount(int count) {
    totalEnemies = count;
    nextSpawnIndex = totalEnemies - count; // Cập nhật nextSpawnIndex
    while (enemies.size() < totalEnemies) {
        float speed = enemies.empty() ? 50.f : enemies[0].getSpeed(); // Mặc định speed nếu rỗng
        enemies.emplace_back(maxHP, speed, maxHP);
    }
}

std::string cEnemyGroup::getTexturePath() const {
    return texturePath;
}

int cEnemyGroup::getFrameSize() const {
    return frameSize;
}

int cEnemyGroup::getFrameCount() const {
    return frameCount;
}

sf::Vector2f cEnemyGroup::getScale() const {
    return scale;
}

// Lấy health của enemy đầu tiên trong group
float cEnemyGroup::getHealth() const {
    if (!enemies.empty()) {
        return enemies.front().getHealth();
    }
    return 0.f; // nếu group rỗng
}

// Lấy speed của enemy đầu tiên trong group
int cEnemyGroup::getSpeed() const {
    if (!enemies.empty()) {
        return static_cast<float>(enemies.front().getSpeed());
    }
    return 0.f; // nếu group rỗng
}


