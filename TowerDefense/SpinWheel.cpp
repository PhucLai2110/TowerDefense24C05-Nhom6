#include "SpinWheel.h"
#include <iostream>
#include <cmath>

SpinWheel::SpinWheel()
    : spinCenter(759, 541.5f),
    spinAngle(0.f),
    isSpinning(false),
    totalSpinDuration(4.0f),
    startAngle(0.f),
    finalAngle(0.f),
    rewardIndex(-1)
{

    okHighlight.setSize(sf::Vector2f(320.f, 25.f));  
    okHighlight.setPosition(495.f, 410.f);           
    okHighlight.setFillColor(sf::Color::Transparent);
    okHighlight.setOutlineThickness(4.f);
    okHighlight.setOutlineColor(sf::Color::Yellow);
    rewards = {
        "100 vàng", "200 vàng", "Tháp miễn phí", "Buff tốc độ",
        "Buff sát thương", "Mảnh bản đồ", "Thêm mạng", "Skin đặc biệt"
    };
}

bool SpinWheel::loadAssets() {
    BTexture.loadFromFile("img/instrucBtn/B.png");
    B.setTexture(BTexture);
    B.setPosition(880, 220);

    if (!spinWheelTexture.loadFromFile("img/spin/caivong.png")) {
        std::cerr << "Không thể load caivong.png\n";
        return false;
    }
    spinWheelSprite.setTexture(spinWheelTexture);
    spinWheelSprite.setScale(0.65f, 0.65f);
    spinWheelSprite.setOrigin(spinWheelTexture.getSize().x / 2.f, spinWheelTexture.getSize().y / 2.f);
    spinWheelSprite.setPosition(506, 363);

    if (!needleTexture.loadFromFile("img/spin/kim.png")) {
        std::cerr << "Không thể load kim.png\n";
        return false;
    }
    needleSprite.setTexture(needleTexture);
    needleSprite.setOrigin(needleTexture.getSize().x / 2, needleTexture.getSize().y);
    needleSprite.setPosition(505, 250);

    if (!noTokenPopupTexture.loadFromFile("img/spin/cant spin.png")) {
        std::cerr << "Không thể load cant spin.png\n";
        return false;
    }
    noTokenPopupSprite.setTexture(noTokenPopupTexture);
    noTokenPopupSprite.setScale(1.02f, 1.02f);
    noTokenPopupSprite.setPosition(320, 148);

    if (!popupSpinTexture.loadFromFile("img/spin/popup_spin.png")) {
        std::cerr << "Không thể load popup_spin.png\n";
        return false;
    }
    popupSpinSprite.setTexture(popupSpinTexture);
    popupSpinSprite.setScale(0.6f, 0.6f);
    popupSpinSprite.setPosition(320, 150);


    // 🔹 Load từng ảnh quà (1 → 8)
    for (int i = 0; i < NUM_SEGMENTS; i++) {
        std::string path = "img/spin/congrats" + std::to_string(i + 1) + ".png";
        if (!rewardTextures[i].loadFromFile(path)) {
            std::cerr << "Không thể load " << path << "\n";
        }
        rewardSprites[i].setTexture(rewardTextures[i]);
        rewardSprites[i].setPosition(650, 350);
        //giữa popup 450 250 là chuẩn
        rewardSprites[i].setScale(0.6f, 0.6f);
        sf::Vector2u size = rewardTextures[i].getSize();
        rewardSprites[i].setOrigin(size.x / 2.f, size.y / 2.f);
    }

    return true;
}

void SpinWheel::reset() {
    spinAngle = 0.f;
    isSpinning = false;
    rewardIndex = -1;
}

void SpinWheel::startSpin() {
    isSpinning = true;
    spinClock.restart();
    startAngle = spinAngle;

    // Quay ít nhất 5 vòng, cộng thêm góc random để tạo cảm giác bất ngờ
    finalAngle = 360.f * 5 + static_cast<float>(rand() % 360);

    rewardIndex = -1; // chưa biết quà cho tới khi vòng dừng
}

void SpinWheel::update() {
    if (isSpinning) {
        float t = spinClock.getElapsedTime().asSeconds();
        if (t >= totalSpinDuration) {
            isSpinning = false;
            spinAngle = startAngle + finalAngle;

            // 🔹 Tính kết quả từ góc
            float angleNormalized = fmod(spinAngle, 360.f);
            if (angleNormalized < 0) angleNormalized += 360.f;

            float anglePerSegment = 360.f / NUM_SEGMENTS;

            rewardIndex = static_cast<int>(floor(angleNormalized / anglePerSegment));
            rewardIndex = (NUM_SEGMENTS - rewardIndex) % NUM_SEGMENTS; // vì hướng xoay có thể ngược


            // Lấy index ảnh congrats
            std::vector<int> segmentToCongrats = {
                3, 2 ,1, 8, 7, 6, 5, 4
            };
            currentRewardSpriteIndex = segmentToCongrats[rewardIndex] - 1;

            showRewardPopup = true;
            rewardPopupClock.restart();

            highlightClock.restart();

            //// THEM8 
            //// Ví dụ: nếu rewardIndex == X nghĩa là trúng "Tháp miễn phí"
            if (rewardIndex == 0) { // ví dụ 2 là vị trí "tower secret"
                gameManager->unlockTower(3, 1);
            }
            else if (rewardIndex == 2) {
                gameManager->unlockTower(0, 1);
            }
            else if (rewardIndex == 4) {
                gameManager->unlockTower(1, 1);
            }
            else if (rewardIndex == 6) {
                gameManager->unlockTower(2, 1);
            }
            else if (rewardIndex == 1) {
                gameManager->addCoin(500);
            }
            else if (rewardIndex == 3) {
                gameManager->addCoin(50);
            }
            else if (rewardIndex == 5) {
                gameManager->addCoin(100);
            }
            else if (rewardIndex == 5) {
                gameManager->addCoin(200);
            }

            if (currentRewardSpriteIndex >= 0 && currentRewardSpriteIndex < NUM_SEGMENTS) {
                rewardSprites[currentRewardSpriteIndex].setScale(0.3f, 0.3f);  // bắt đầu nhỏ hơn scale gốc
                sf::Color c = rewardSprites[currentRewardSpriteIndex].getColor();
                c.a = 0;
                rewardSprites[currentRewardSpriteIndex].setColor(c);
            }
        }
        else {
            float progress = t / totalSpinDuration;
            float eased = 1 - pow(1 - progress, 3);
            spinAngle = startAngle + finalAngle * eased;
        }
    }
    if (showRewardPopup) {
        float time = highlightClock.getElapsedTime().asSeconds();
        float alpha = (std::sin(time * 6.f) + 1.f) / 2.f * 255; // alpha dao động 0..255

        sf::Color color = okHighlight.getOutlineColor();
        color.a = static_cast<sf::Uint8>(alpha);
        okHighlight.setOutlineColor(color);
        float elapsed = rewardPopupClock.getElapsedTime().asSeconds();
        if (elapsed < popupShowDuration) {
            float progress = elapsed / popupShowDuration;
            float baseScale = 0.6f;
            float scale = baseScale * (0.5f + 0.5f * progress);  // scale từ 0.3 → 0.6
            sf::Uint8 alpha = static_cast<sf::Uint8>(255 * progress);

            if (currentRewardSpriteIndex >= 0 && currentRewardSpriteIndex < NUM_SEGMENTS) {
                rewardSprites[currentRewardSpriteIndex].setScale(scale, scale);
                sf::Color c = rewardSprites[currentRewardSpriteIndex].getColor();
                c.a = alpha;
                rewardSprites[currentRewardSpriteIndex].setColor(c);
            }
        }
        else {
            if (currentRewardSpriteIndex >= 0 && currentRewardSpriteIndex < NUM_SEGMENTS) {
                rewardSprites[currentRewardSpriteIndex].setScale(0.6f, 0.6f);
                sf::Color c = rewardSprites[currentRewardSpriteIndex].getColor();
                c.a = 255;
                rewardSprites[currentRewardSpriteIndex].setColor(c);
            }
        }
    }
}



void SpinWheel::draw(GameManager &gamemanager, sf::RenderWindow& window, sf::Font& font, int tokens, bool canSpin) {
    gamemanager.coinSprite.setPosition(750, 198);
    gamemanager.coinSprite.setScale(0.5f, 0.5f);
    gamemanager.tokenSprite.setPosition(680, 200);
    gamemanager.tokenSprite.setScale(0.75f, 0.75f);
    gamemanager.coinText.setPosition(790, 205);
    gamemanager.tokenText.setPosition(720, 205);

    window.draw(popupSpinSprite);
    spinWheelSprite.setRotation(spinAngle);
    window.draw(spinWheelSprite);
    window.draw(needleSprite);
    window.draw(B);

    gamemanager.coinDraw();
    gamemanager.tokenDraw();
    if (showNoTokenPopup) {
        window.draw(noTokenPopupSprite);
    }

    if (showRewardPopup) {
        drawRewardPopup(window, font);
        window.draw(okHighlight);
    }
}

void SpinWheel::drawRewardPopup(sf::RenderWindow& window, sf::Font& font) {
    if (rewardIndex == -1) return;

    // Vẽ ảnh quà trực tiếp
    if (currentRewardSpriteIndex >= 0 && currentRewardSpriteIndex < NUM_SEGMENTS) {
        window.draw(rewardSprites[currentRewardSpriteIndex]);
    }

}
void SpinWheel::triggerNoTokenPopup() {
    showNoTokenPopup = true;
}

void SpinWheel::closeNoTokenPopup() {
    showNoTokenPopup = false;
}
