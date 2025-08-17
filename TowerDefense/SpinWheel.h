#pragma once
#include <SFML/Graphics.hpp>
#include "Inventory.h"
#include "GameManager.h"
#include <vector>
#include <string>

class SpinWheel {
public:
    static const int NUM_SEGMENTS = 8; // 8 ô trên vòng quay

    SpinWheel();
    bool loadAssets();
    void startSpin();
    void update();
    void draw(GameManager &gamemanager, sf::RenderWindow& window, sf::Font& font, int tokens, bool canSpin);

    bool hasReward() const { return rewardIndex != -1; }
    void drawRewardPopup(sf::RenderWindow& window, sf::Font& font);
    void reset(); // reset trạng thái khi vào màn hình spin
    bool isSpinningNow() const { return isSpinning; }
    void triggerNoTokenPopup();
    bool isNoTokenPopupVisible() const { return showNoTokenPopup; }

    void closeNoTokenPopup();
    bool showRewardPopup = false; // để kiểm soát hiển thị quà

    void setGameManager(GameManager* gm) { gameManager = gm; }

    sf::Texture BTexture;
    sf::Sprite B;

private:
    bool canSpin = false;

    GameManager* gameManager;
    std::vector<int> segmentToCongrats = {
                3, 2 ,1, 8, 7, 6, 5, 4

    };

    sf::Texture spinWheelTexture;
    sf::Sprite spinWheelSprite;

    sf::Texture needleTexture;
    sf::Sprite needleSprite;

    sf::Texture popupSpinTexture;
    sf::Sprite popupSpinSprite;

    std::vector<std::string> rewards;

    sf::Texture rewardTextures[NUM_SEGMENTS];
    sf::Sprite rewardSprites[NUM_SEGMENTS];
    // popup background for congrats
    sf::Texture popupBackgroundTexture;
    sf::Sprite  popupBackgroundSprite;

    sf::Texture noTokenPopupTexture;
    sf::Sprite noTokenPopupSprite;
    bool showNoTokenPopup = false;


    sf::Vector2f spinCenter;
    float spinAngle;
    bool isSpinning;
    sf::Clock spinClock;
    float totalSpinDuration;
    float startAngle;
    float finalAngle;
    int rewardIndex;
    int currentRewardSpriteIndex;   // Chỉ số ảnh congrats trúng thưởng (0..7)

    // Thêm biến
    sf::Clock rewardPopupClock;      // Đếm thời gian popup hiện
    float popupShowDuration = 0.5f; // Thời gian fade-in + scale-up

    sf::RectangleShape okHighlight;
    sf::Clock highlightClock;  // để tạo hiệu ứng nhấp nháy
};
