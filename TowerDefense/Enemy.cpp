#include "Enemy.h"
#include "Bullet.h"
#include <fstream>
#include <sstream>

cenemy::cenemy(float hp, float spd, float maxHP)
    : health(hp), speed(spd), maxHealth(maxHP) {
}
int cenemy::getPathIndex() const {
    return currentTarget;
}

// Lấy tiến độ di chuyển giữa hai điểm
float cenemy::getProgress() const {
    return progress;
}

// Lấy máu hiện tại
float cenemy::getHealth() const {
    return health;
}

// Kiểm tra enemy đã spawn chưa
bool cenemy::isSpawned() const {
    return spawned;
}

// Đặt chỉ số điểm trên đường đi
void cenemy::setPathIndex(int index) {
    currentTarget = index;
}

// Đặt tiến độ di chuyển
void cenemy::setProgress(float prog) {
    progress = prog;
}

// Đặt máu
void cenemy::setHealth(float hp) {
    health = hp;
}

// Đặt trạng thái spawn
void cenemy::setSpawned(bool isSpawned) {
    spawned = isSpawned;
}


bool cenemy::isDead() const {
    return health <= 0.0f;
}

sf::Vector2f cenemy::getPosition() const {
    return sprite.getPosition();
}

void cenemy::takeDamage(int damage) {
    health -= damage;
    if (health < 0) health = 0;
}

bool cenemy::loadTexture(const std::string& filename, int size, int frame) {
    if (!texture.loadFromFile(filename)) return false;
    sprite.setTexture(texture);

    // Khởi tạo kích thước mỗi khung và animation
    frameSize = sf::Vector2i(size, size);   // tùy theo ảnh enemy 
    frameCount = frame;
    frameDuration = 0.15f;
    currentFrame = 0;
    frameTimer = 0.0f;

    sprite.setTextureRect(sf::IntRect(0, 0, frameSize.x, frameSize.y));
    return true;
}

bool cenemy::loadPathFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    float row, col;
    while (file >> row >> col) {
        // Giả sử mỗi ô = 64x64 pixel
        path.push_back(sf::Vector2f(col * 64.f, row * 64.f));
    }

    if (!path.empty()) sprite.setPosition(path[0]);
    return true;
}

bool cenemy::loadHeartTextures(const std::vector<std::string>& filenames) {
    if (filenames.size() != 5) return false;

    for (int i = 0; i < 5; ++i) {
        if (!heartTextures[i].loadFromFile(filenames[i])) {
            return false;
        }
    }

    heartSprite.setTexture(heartTextures[4]); // mặc định full máu
    heartSprite.setScale(0.7f, 0.7f);
    return true;
}


void cenemy::update(float deltaTime) {
    if (currentTarget >= path.size()) return;

    sf::Vector2f currentPos = sprite.getPosition();
    sf::Vector2f targetPos = path[currentTarget];
    sf::Vector2f direction = targetPos - currentPos;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length < 1.0f) {
        currentTarget++;
        progress = 0.0f; // reset progress khi tới target mới
    }
    else {
        sf::Vector2f velocity = direction / length * speed;
        sprite.move(velocity * deltaTime);

        // Cập nhật progress
        float segmentLength = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (segmentLength > 0)
            progress = std::min(1.0f, progress + (speed * deltaTime) / segmentLength);
    }

    // Cập nhật animation
    frameTimer += deltaTime;
    if (frameTimer >= frameDuration) {
        frameTimer = 0.0f;
        currentFrame = (currentFrame + 1) % frameCount;
        sprite.setTextureRect(sf::IntRect(currentFrame * frameSize.x, 0, frameSize.x, frameSize.y));
    }

    // Cập nhật health heart
    int heartIndex = static_cast<int>((health / maxHealth) * 4);
    if (heartIndex < 0) heartIndex = 0;
    if (heartIndex > 4) heartIndex = 4;
    heartSprite.setTexture(heartTextures[heartIndex]);

    sf::Vector2f pos = sprite.getPosition();
    heartSprite.setPosition(pos.x, pos.y - 5);
}





void cenemy::draw(sf::RenderWindow& window) {
    window.draw(sprite);
    window.draw(heartSprite);
}

void cenemy::setScale(float x, float y) {
    sprite.setScale(x, y);
}

bool cenemy::isFinished() const {
    return currentTarget >= path.size();
}

sf::FloatRect cenemy::getBounds() const {
    return sprite.getGlobalBounds();
}

int cenemy::getSpeed() const {
    return speed;
}

float cenemy::getMaxHealth() const {
    return maxHealth;
}