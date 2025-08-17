#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Map.h"
#include "EnemyGroup.h"
#include "Tower.h"
#include "Bullet.h"
#include "Button.h"
#include "Inventory.h"

class GameManager {
private:
    sf::RenderWindow& window;
    sf::Font font;

    Inventory inventory;

    bool loggedIn;

    cmap map;
    std::vector<cEnemyGroup*> enemyGroups;
    std::vector<ctower> towers;
    std::vector<cBullet> bullets;

    std::vector<sf::Vector2f> towerPositions;
    std::string selectedMap;
    int currentMapIndex;
    std::string pathFile, towerTextureFile;

    sf::RectangleShape selector;
    int selectedIndex = 0;

    float countdown = 10.f;
    bool isWaiting = true;
    bool isPaused = false;
    bool showPausePopup = false;
    int pauseSelectedIndex = 0;
    sf::RectangleShape pauseSelector;
    bool returnToMenu = false;
    std::vector<sf::Vector2f> pauseButtonPositions = {
    {373, 273}, {666, 273}, // hàng 1
    {373, 359}, {666, 359}, // hàng 2
    {373, 444}, {666, 444}  // hàng 3
    };

    sf::Texture popupPauseTexture;
    sf::Sprite popupPause;
    sf::Texture pauseTexture;
    sf::Sprite pauseBtn;

    bool showInstruction = false;
    int instructionPage = 0;

    sf::Texture instructionTextures[3], leftBtnTexture, rightBtnTexture, left2BtnTexture, right2BtnTexture;
    sf::Sprite instructionSprite, leftBtnSprite, rightBtnSprite, left2BtnSprite, right2BtnSprite;
    Button backBtn;
    sf::Clock pageChangeClock; // Đồng hồ để theo dõi thời gian giữa các lần chuyển trang
    float pageChangeDelay;

    int settingsIndex = 0;
    bool showSettingsMenu = false;
    sf::Music gameMusic;
    int volumeLevel = 10; // 0 to 10
    const float volumeMap[6] = { 0.f, 20.f, 40.f, 60.f, 80.f, 100.f };

    sf::Texture volumeTextures[6];
    sf::Sprite volumeSprite;

    // Tower popup
    sf::Texture towerPopupTexture1, towerPopupTexture2, towerPopupLockedTexture;
    sf::Sprite towerPopup1, towerPopup2, towerPopupLocked;
    std::vector<int> towerTypes;
    bool showTowerMenu = false;
    int selectedTowerType = 0;
    int towerCost = 0;
    sf::Text towerDescription;
    std::string towerDescriptions[4][2] = {
    { "Cost: 0 \nDamage: 40\nFire rate: 1 shot/sec",
      "Cost:250\nDamage: 30\nFire rate: 2 shots/sec" },
    { "Cost: 200 \nDamage: 40\nFire rate: 1 shot/sec",
      "Cost:250\nDamage: 30\nFire rate: 2 shots/sec" },
    { "Cost: 200 \nDamage: 40\nFire rate: 1 shot/sec",
      "Cost:250\nDamage: 30\nFire rate: 2 shots/sec" },
    { "Cost: 200 \nDamage: 40\nFire rate: 1 shot/sec",
      "Cost:250\nDamage: 30\nFire rate: 2 shots/sec" } };

    bool isDefeated = false;
    sf::Texture defeatTexture;
    sf::Sprite defeatPopup;

    bool isVictory = false;
    sf::Texture victoryTexture;
    sf::Sprite victoryPopup;
    int endgameSelectedIndex = 0;

    sf::Texture saveLoadPopupTexture;
    sf::Sprite saveLoadPopupSprite;

    sf::Texture saveErrorTexture;
    sf::Sprite saveErrorSprite;


    bool showSaveMenu = false;
    int saveSlotIndex = 0;

    bool showSaveError = false;

    sf::Clock clock;
public:
    sf::Texture coinTexture;
    sf::Sprite coinSprite;

    sf::Texture tokenTexture;
    sf::Sprite tokenSprite;

    sf::Text coinText;
    sf::Text tokenText;
    std::vector<std::vector<bool>> unlockedTowersForMaps;
    void setReturnToMenu();

public:
    GameManager(sf::RenderWindow& win);
    void run();
    bool shouldReturnToMenu() const { return returnToMenu; }
    bool useSpinToken();
    int getSpinTokens() const;
    void startGame(const std::string& mapName);
    bool isVictoryState();
    Inventory& getInventory() { return inventory; }
    sf::Font getFont() { return font; }
    void tokenDraw();
    void coinDraw();
    void setLoginStatus(bool status) { loggedIn = status; }
    bool getLoginStatus() const { return loggedIn; }
    void loadGame(int slot);
    std::string getSelectedMap() const { return selectedMap; }
    void unlockTower(int mapIndex, int towerType);
    int getCurrentMapIndex() const;
    void addCoin(int);
    void saveUnlockState(const std::string& filename = "unlocked_towers.txt");
    void loadUnlockState(const std::string& filename = "unlocked_towers.txt");
    void unlockNextMap() {
        if (currentMapIndex + 1 < unlockedTowersForMaps.size()) {
            // Mở khóa tất cả towers của map tiếp theo
            for (size_t i = 0; i < unlockedTowersForMaps[currentMapIndex + 1].size(); i++) {
                unlockedTowersForMaps[currentMapIndex + 1][0] = true; // Ít nhất tower đầu tiên được mở
            }
            saveUnlockState();
        }
    }

private:
    void loadMapAndAssets();
    void handleEvents();
    void update(float deltaTime);
    void render();
    void handleTowerPopupInput(sf::Event& event);
    void handlePausePopup(sf::Event& event);
    void placeTower(int type, ctower);
    int getTotalAliveEnemies();
    ctower createTowerByType(int type, sf::Vector2f);
    void setVolume(float volume);
    void saveGame(int slot);
};
