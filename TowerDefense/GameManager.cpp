#include "GameManager.h"
#include <iostream>
#include <algorithm>


#define MAP_ROWS 12
#define MAP_COLS 20
#define TILE_SIZE 64

bool GameManager::useSpinToken() {
    if (inventory.spendToken()) {
        return true;
    }
    return false;
}

int GameManager::getSpinTokens() const { return inventory.getTokens(); }

void GameManager::tokenDraw() {
    window.draw(tokenSprite);
    tokenText.setFont(font);
    tokenText.setCharacterSize(20);
    tokenText.setFillColor(sf::Color::White);
    tokenText.setString(std::to_string(inventory.getTokens()));
    window.draw(tokenText);
}

void GameManager::coinDraw() {
    window.draw(coinSprite);
    coinText.setFont(font);
    coinText.setCharacterSize(20);
    coinText.setFillColor(sf::Color::White);
    coinText.setString(std::to_string(inventory.getCoins()));
    window.draw(coinText);
}

void GameManager::setReturnToMenu() {
    returnToMenu = false;
}

GameManager::GameManager(sf::RenderWindow& win)
    : window(win) {
    font.loadFromFile("Pixel Sans Serif.ttf");

    loggedIn = true;

    selector.setSize(sf::Vector2f(TILE_SIZE, TILE_SIZE));
    selector.setFillColor(sf::Color::Transparent);
    selector.setOutlineColor(sf::Color::Yellow);
    selector.setOutlineThickness(2.f);

    pauseSelector.setSize(sf::Vector2f(250, 60));
    pauseSelector.setFillColor(sf::Color::Transparent);
    pauseSelector.setOutlineColor(sf::Color::Yellow);
    pauseSelector.setOutlineThickness(3.f);

    pageChangeDelay = 0.3f;

    clock.restart();

    if (!gameMusic.openFromFile("sound/1-03. Subwoofer Lullaby.ogg")) {
        std::cerr << "Khong the mo file music\n";
    }
    gameMusic.setLoop(true);
    gameMusic.setVolume(volumeLevel);

    if (!coinTexture.loadFromFile("img/spin/inventory/coin.png")) {
        std::cout << "Error loading coin.png\n";
    }
    coinSprite.setTexture(coinTexture);

    if (!tokenTexture.loadFromFile("img/spin/token.png")) {
        std::cout << "Error loading token.png\n";
    }
    tokenSprite.setTexture(tokenTexture);

    towerDescription.setFont(font);
    towerDescription.setCharacterSize(16);
    towerDescription.setFillColor(sf::Color::Black);

    if (!saveLoadPopupTexture.loadFromFile("img/menu/load/pop-up save.png")) {
        std::cerr << "Khong the load save_load_popup.png\n";
    }
    saveLoadPopupSprite.setTexture(saveLoadPopupTexture);
    saveLoadPopupSprite.setPosition(320, 150); // chỉnh vị trí theo ảnh

    saveErrorTexture.loadFromFile("img/menu/load/save game - ko dc.png");
    saveErrorSprite.setTexture(saveErrorTexture);
    saveErrorSprite.setPosition(320, 150);

    unlockedTowersForMaps = {
        { true, false }, // Farm
        { true, false }, // Space
        { true, false }, // Beach
        { true, false }  // Dungeon
    };


    loadUnlockState();
}

void GameManager::setVolume(float volume) {
    volumeLevel = volume;
    gameMusic.setVolume(volume);
}

void GameManager::startGame(const std::string& mapName) {
    if (gameMusic.getStatus() != sf::Music::Playing)
        gameMusic.play();

    //Reset trạng thái
    towers.clear();
    bullets.clear();
    for (auto group : enemyGroups) delete group;
    enemyGroups.clear();

    isDefeated = false;
    isVictory = false;
    isPaused = false;
    showTowerMenu = false;
    showPausePopup = false;
    isWaiting = true;
    countdown = 10.f; // đếm ngược trước khi spawn
    selectedIndex = 0;
    pauseSelectedIndex = 0;

    map.resetTowers();

    selectedMap = mapName;
    if (selectedMap == "Farm") {
        currentMapIndex = 0;
        // Đảm bảo tháp mặc định cho Farm được mở khóa
        unlockedTowersForMaps[0][0] = true;
    }
    else if (selectedMap == "Space") {
        currentMapIndex = 1;
        unlockedTowersForMaps[1][0] = true;
    }
    else if (selectedMap == "Beach") {
        currentMapIndex = 2;
        unlockedTowersForMaps[2][0] = true;
    }
    else if (selectedMap == "Dungeon") {
        currentMapIndex = 3;
        unlockedTowersForMaps[3][0] = true;
    }

    // Lưu trạng thái mở khóa để duy trì thay đổi
    saveUnlockState();

    // Load lại tài nguyên cho map
    loadMapAndAssets();

    map.setTowerPlacements(towerPositions);

    clock.restart();
}

bool GameManager::isVictoryState() {
    return isVictory;
}

void GameManager::run() {
    while (window.isOpen()) {
        handleEvents();

        if (returnToMenu) {
            return; 
        }

        float deltaTime = clock.restart().asSeconds();

        if (!isPaused) update(deltaTime);

        render();
    }
}

void GameManager::loadMapAndAssets() {
    if (selectedMap == "Farm") {
        map.LoadTexturemap(1, "map1.png");
        pathFile = "path.txt";
        towerTextureFile = "img/map1/tower1.png";
        towerPositions = { {5, 6}, {6, 11} };

        auto duckGroup = new cEnemyGroup(5, 100.f, 50.f);
        duckGroup->loadTextureForAll("img/map1/duck.png", 64, 4);
        duckGroup->loadPathForAll(pathFile);
        duckGroup->setScaleForAll(2.f, 2.f);
        enemyGroups.push_back(duckGroup);

        auto cowGroup = new cEnemyGroup(5, 40.f, 100.f);
        cowGroup->loadTextureForAll("img/map1/cow.png", 200, 4);
        cowGroup->loadPathForAll(pathFile);
        cowGroup->setScaleForAll(0.5f, 0.5f);
        cowGroup->setSpawnDelay(2.5f);
        cowGroup->setStartDelay(5.f);
        enemyGroups.push_back(cowGroup);

        auto sheepGroup = new cEnemyGroup(5, 70.f, 70.f);
        sheepGroup->loadTextureForAll("img/map1/sheep.png", 64, 4);
        sheepGroup->loadPathForAll(pathFile);
        sheepGroup->setScaleForAll(1.5f, 1.5f);
        sheepGroup->setSpawnDelay(1.6f);
        sheepGroup->setStartDelay(10.4f);
        enemyGroups.push_back(sheepGroup);

        towerPopupTexture1.loadFromFile("img/menu/choosetower/choosetower1.png");
        towerPopupTexture2.loadFromFile("img/menu/choosetower/choosetower5.png");
    }
    else if (selectedMap == "Space") {
        map.LoadTexturemap(2, "map2.jpg");
        pathFile = "path2.txt";
        towerTextureFile = "img/map2/tower1.png";
        towerPositions = { {4.5, 4.5}, {2.5, 12.5}, {10, 8.5} };

        auto alienGroup = new cEnemyGroup(8, 200.f, 60.f);
        alienGroup->loadTextureForAll("img/map2/belien.png", 64, 3);
        alienGroup->loadPathForAll(pathFile);
        alienGroup->setScaleForAll(1.f, 1.f);
        enemyGroups.push_back(alienGroup);

        auto alienGroup2 = new cEnemyGroup(8, 250.f, 60.f);
        alienGroup2->loadTextureForAll("img/map2/celien.png", 64, 3);
        alienGroup2->loadPathForAll(pathFile);
        alienGroup2->setSpawnDelay(4.2f);
        alienGroup2->setStartDelay(7.4f);
        enemyGroups.push_back(alienGroup2);

        auto alienGroup3 = new cEnemyGroup(8, 250.f, 60.f);
        alienGroup3->loadTextureForAll("img/map2/delien.png", 64, 3);
        alienGroup3->loadPathForAll(pathFile);
        alienGroup3->setSpawnDelay(3.f);
        alienGroup3->setStartDelay(10.6f);
        enemyGroups.push_back(alienGroup3);

        towerPopupTexture1.loadFromFile("img/menu/choosetower/choosetower2.png");
        towerPopupTexture2.loadFromFile("img/menu/choosetower/choosetower6.png");
    }

    else if (selectedMap == "Beach") {
        map.LoadTexturemap(3, "beach.png");
        pathFile = "path3.txt";
        towerTextureFile = "img/map3/tower1.png";
        towerPositions = { {6, 1}, {3, 9} ,{ 6, 12 } ,{5, 16} };

        auto fish1 = new cEnemyGroup(8, 200.f, 60.f);
        fish1->loadTextureForAll("img/map3/fish.png", 64, 2);
        fish1->loadPathForAll(pathFile);
        fish1->setScaleForAll(2.f, 2.f);
        enemyGroups.push_back(fish1);

        auto fish2 = new cEnemyGroup(8, 300.f, 60.f);
        fish2->loadTextureForAll("img/map3/turtle.png", 64, 4);
        fish2->loadPathForAll(pathFile);
        fish2->setScaleForAll(2.f, 2.f);
        fish2->setSpawnDelay(4.2f);
        fish2->setStartDelay(7.4f);
        enemyGroups.push_back(fish2);

        auto fish3 = new cEnemyGroup(8, 300.f, 60.f);
        fish3->loadTextureForAll("img/map3/blobfish.png", 64, 2);
        fish3->loadPathForAll(pathFile);
        fish3->setScaleForAll(2.f, 2.f);
        fish3->setSpawnDelay(3.f);
        fish3->setStartDelay(10.6f);
        enemyGroups.push_back(fish3);

        towerPopupTexture1.loadFromFile("img/menu/choosetower/choosetower3.png");
        towerPopupTexture2.loadFromFile("img/menu/choosetower/choosetower7.png");
    }

    else if (selectedMap == "Dungeon") {
        map.LoadTexturemap(4, "map4.png");
        pathFile = "path4.txt";
        towerTextureFile = "img/map4/tower1.png";
        towerPositions = { {6, 2.5}, {2, 11.5} };

        auto hollow = new cEnemyGroup(10, 200.f, 20.f);
        hollow->loadTextureForAll("img/map4/hollow.png", 64, 3);
        hollow->loadPathForAll(pathFile);
        hollow->setSpawnDelay(5.f);
        enemyGroups.push_back(hollow);

        auto demon = new cEnemyGroup(10, 200.f, 20.f);
        demon->loadTextureForAll("img/map4/demon.png", 64, 3);
        demon->loadPathForAll(pathFile);
        demon->setSpawnDelay(4.2f);
        demon->setStartDelay(7.4f);
        enemyGroups.push_back(demon);

        auto ghost = new cEnemyGroup(10, 200.f, 20.f);
        ghost->loadTextureForAll("img/map4/ghost.png", 64, 3);
        ghost->loadPathForAll(pathFile);
        ghost->setSpawnDelay(3.f);
        ghost->setStartDelay(10.6f);
        enemyGroups.push_back(ghost);

        towerPopupTexture1.loadFromFile("img/menu/choosetower/choosetower4.png");
        towerPopupTexture2.loadFromFile("img/menu/choosetower/choosetower8.png");
    }

    towerPopup1.setTexture(towerPopupTexture1);
    towerPopup2.setTexture(towerPopupTexture2);
    towerPopup1.setPosition(320, 150);
    towerPopup2.setPosition(320, 150);

    towerPopupLockedTexture.loadFromFile("img/menu/choosetower/lock_tower.png");
    towerPopupLocked.setTexture(towerPopupLockedTexture);
    towerPopupLocked.setPosition(410, 270);

    map.setTowerPlacements(towerPositions);
    cBullet::loadSharedTexture();

    defeatTexture.loadFromFile("img/menu/defeat.png");
    defeatPopup.setTexture(defeatTexture);
    defeatPopup.setPosition(320, 150); // đặt giữa màn hình

    victoryTexture.loadFromFile("img/menu/victory.png");
    victoryPopup.setTexture(victoryTexture);
    victoryPopup.setPosition(320, 150); // đặt giữa màn hình

    popupPauseTexture.loadFromFile("img/menu/resume/pause.png");
    popupPause.setTexture(popupPauseTexture);
    popupPause.setPosition(320, 150);

    pauseTexture.loadFromFile("img/menu/resume/settings_icon.png");
    pauseBtn.setTexture(pauseTexture);
    pauseBtn.setPosition(1232, 1);

    for (int i = 0; i < 3; ++i) {
        std::string path = "img/menu/instruction_" + std::to_string(i + 1) + ".png";
        if (!instructionTextures[i].loadFromFile(path)) {
            std::cerr << "Khong the load " << path << "\n";;
        }
    }
    instructionSprite.setTexture(instructionTextures[0]);
    instructionSprite.setPosition(380, 70); // điều chỉnh theo vị trí mong muốn

    if (!leftBtnTexture.loadFromFile("img/menu/left.png") ||
        !rightBtnTexture.loadFromFile("img/menu/right.png")) {
        std::cerr << "Khong the load nut chuyen trang instruction\n";
    }
    leftBtnSprite.setTexture(leftBtnTexture);
    rightBtnSprite.setTexture(rightBtnTexture);
    leftBtnSprite.setPosition(400, 490);  // góc trái instruction
    rightBtnSprite.setPosition(910, 490); // góc phải instruction

    if (!left2BtnTexture.loadFromFile("img/menu/left.png") ||
        !right2BtnTexture.loadFromFile("img/menu/right.png")) {
        std::cerr << "Khong the load nut chuyen trang\n";
    }
    left2BtnSprite.setTexture(left2BtnTexture);
    right2BtnSprite.setTexture(right2BtnTexture);
    left2BtnSprite.setScale(2.0f, 2.0f);
    right2BtnSprite.setScale(2.0f, 2.0f);
    left2BtnSprite.setPosition(320, 320);  // góc trái instruction
    right2BtnSprite.setPosition(810, 320); // góc phải instruction

    for (int i = 0; i < 6; ++i) {
        std::string path = "img/menu/settings_volume" + std::to_string(i) + ".png";
        if (!volumeTextures[i].loadFromFile(path)) {
            std::cerr << "Khong the load " << path << "\n";
        }
    }
}

void GameManager::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();

        if ((isVictory || isDefeated) && event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up)
                endgameSelectedIndex = (endgameSelectedIndex - 1 + 2) % 2;
            else if (event.key.code == sf::Keyboard::Down)
                endgameSelectedIndex = (endgameSelectedIndex + 1) % 2;
            else if (event.key.code == sf::Keyboard::Enter) {
                if (endgameSelectedIndex == 1) {
                    // Replay
                    towers.clear();
                    bullets.clear();
                    for (auto group : enemyGroups) delete group;
                    enemyGroups.clear();
                    map.resetTowers();
                    loadMapAndAssets();
                    isPaused = false;
                    isDefeated = false;
                    isVictory = false;
                    isWaiting = true;
                    countdown = 10.f;
                    selectedIndex = 0;
                    selectedTowerType = 0;
                    showTowerMenu = false;
                }
                else if (endgameSelectedIndex == 0) {
                    // Back to Menu
                    gameMusic.stop();
                    returnToMenu = true;

                }
            }
            return; // Ngăn xử lý tiếp các input khác khi đang ở popup
        }


        if (showPausePopup && event.type == sf::Event::KeyPressed) {
            handlePausePopup(event);
            continue;
        }

        if (showSaveError && event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Enter) {
                showSaveError = false;
                return; // Ngăn không cho xử lý tiếp xuống dưới
            }
        }


        if ((showSaveMenu) && event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Up) {
                saveSlotIndex = (saveSlotIndex - 1 + 4) % 4;
            }
            else if (event.key.code == sf::Keyboard::Down) {
                saveSlotIndex = (saveSlotIndex + 1) % 4;
            }
            else if (event.key.code == sf::Keyboard::Enter) {
                if (!loggedIn) {
                    showSaveError = true;
                } 
                else {
                   if (showSaveMenu) saveGame(saveSlotIndex);
                    showSaveMenu = false;
                    showPausePopup = true;
                } 
            }
            else if (event.key.code == sf::Keyboard::Escape) {
                showSaveMenu = false;
                showPausePopup = true;
            }
            return;
        }


        if (showInstruction && event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                showInstruction = false;
                showPausePopup = true;
            }
            if (pageChangeClock.getElapsedTime().asSeconds() >= pageChangeDelay) {
                if (event.key.code == sf::Keyboard::Left && instructionPage > 0) {
                    instructionPage--;
                    instructionSprite.setTexture(instructionTextures[instructionPage]);
                    pageChangeClock.restart();
                }
                else if (event.key.code == sf::Keyboard::Right && instructionPage < 2) {
                    instructionPage++;
                    instructionSprite.setTexture(instructionTextures[instructionPage]);
                    pageChangeClock.restart();
                }
            }
            continue;
        }

        if (showSettingsMenu) {
            if (event.key.code == sf::Keyboard::Escape) {
                showSettingsMenu = false;
                showPausePopup = true;
            }
            if (event.key.code == sf::Keyboard::Up && settingsIndex > 0)
                settingsIndex--;
            else if (event.key.code == sf::Keyboard::Down && settingsIndex < 1- 1)
                settingsIndex++;
            else if (event.key.code == sf::Keyboard::Left && volumeLevel > 0) {
                volumeLevel -= 2;
                volumeLevel = std::max(0, volumeLevel);
                int index = volumeLevel / 2;
                if (volumeLevel == 0) {
                    gameMusic.stop();
                }
                else {
                    if (gameMusic.getStatus() != sf::Music::Playing)
                        gameMusic.play();
                }
                gameMusic.setVolume(volumeMap[index]);
            }
            else if (event.key.code == sf::Keyboard::Right && volumeLevel < 10) {
                volumeLevel += 2;
                volumeLevel = std::min(10, volumeLevel);
                int index = volumeLevel / 2;
                if (gameMusic.getStatus() != sf::Music::Playing)
                    gameMusic.play();
                gameMusic.setVolume(volumeMap[index]);
            }
            continue;
        }

        if (showTowerMenu) {
            handleTowerPopupInput(event);
            continue;
        }

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Right)
                selectedIndex = (selectedIndex + 1) % towerPositions.size();
            else if (event.key.code == sf::Keyboard::Left)
                selectedIndex = (selectedIndex - 1 + towerPositions.size()) % towerPositions.size();
            else if (event.key.code == sf::Keyboard::Enter) {
                    if (!map.isOccupied(selectedIndex)) {
                        isPaused = true;
                        showTowerMenu = true;
                        selectedTowerType = 0;
                    }
            }
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space) {
                if (!showTowerMenu) { 
                    isPaused = !isPaused;
                    showPausePopup = isPaused;
                }
            }
        }
    }
}

void GameManager::handleTowerPopupInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Right || event.key.code == sf::Keyboard::Down)
            selectedTowerType = (selectedTowerType + 1) % 2;
        else if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::Up)
            selectedTowerType = (selectedTowerType - 1 + 2) % 2;
        else if (event.key.code == sf::Keyboard::Enter) {
            if (unlockedTowersForMaps[currentMapIndex][selectedTowerType]) {
                sf::Vector2f tile = towerPositions[selectedIndex];
                sf::Vector2f pos((tile.y + 0.5f) * TILE_SIZE, tile.x * TILE_SIZE);
                ctower t = createTowerByType(selectedTowerType, pos);
                if (inventory.getCoins() - towerCost >= 0) {
                    std::cout << unlockedTowersForMaps[currentMapIndex][selectedTowerType];
                    inventory.spendCoins(towerCost);
                    placeTower(selectedTowerType, t);
                    showTowerMenu = false;
                    isPaused = false;
                }
            }
            else {
                
            }
        }
        else if (event.key.code == sf::Keyboard::Escape) {
            showTowerMenu = false;
            isPaused = false;
        }
    }
}

void GameManager::handlePausePopup(sf::Event& event) {
     if (showPausePopup && event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Right) {
            if (pauseSelectedIndex % 2 == 0) pauseSelectedIndex++;
        }
        else if (event.key.code == sf::Keyboard::Left) {
            if (pauseSelectedIndex % 2 == 1) pauseSelectedIndex--;
        }
        else if (event.key.code == sf::Keyboard::Down) {
            if (pauseSelectedIndex + 2 < 6) pauseSelectedIndex += 2;
        }
        else if (event.key.code == sf::Keyboard::Up) {
            if (pauseSelectedIndex - 2 >= 0) pauseSelectedIndex -= 2;
        }
        else if (event.key.code == sf::Keyboard::Enter) {
            switch (pauseSelectedIndex) {
            case 0: // Resume
                isPaused = false;
                showPausePopup = false;
                break;
            case 1: // Replay
                towers.clear();
                bullets.clear();
                for (auto group : enemyGroups) {
                    delete group; // nếu dùng con trỏ
                }
                enemyGroups.clear();
                map.resetTowers();
                loadMapAndAssets(); // load lại map + enemy
                isPaused = false;
                showPausePopup = false;

                isPaused = false;
                showPausePopup = false;
                isDefeated = false;
                isVictory = false;
                isWaiting = true;
                countdown = 10.f;

                selectedIndex = 0;
                selectedTowerType = 0;
                showTowerMenu = false;
                break;
            case 2:
                showSettingsMenu = true;
                showPausePopup = false;
                break;
            case 3: // Save
                showSaveMenu = true;
                showPausePopup = false;
                saveSlotIndex = 0;
                break;
            case 4: // Help
                showInstruction = true;
                showPausePopup = false;
                break;
            case 5:
                gameMusic.stop();
                returnToMenu = true;
                return;
            }
        }
    }
}

ctower GameManager::createTowerByType(int type, sf::Vector2f pos) {
    if (type == 0 && selectedMap == "Farm") {
        towerCost = 0;
        return ctower(pos, 500.f, 1.0f, 40);
    }
    else if (type == 0) {
        towerCost = 200;
        return ctower(pos, 500.f, 1.0f, 40);
    }
    else if (type == 1) {
        towerCost = 250;
        return ctower(pos, 500.f, 2.0f, 30); 
    }
}

void GameManager::placeTower(int type, ctower t) {
    ctower newTower = t;
    if (selectedMap == "Farm") {
        if (selectedTowerType == 0)
            newTower.loadTexture("img/map1/tower1.png", 128, 128);
        else
            newTower.loadTexture("img/map1/tower2.png", 128, 128);
    }
    else if (selectedMap == "Space") {
        if (selectedTowerType == 0)
            newTower.loadTexture("img/map2/tower1.png", 128, 128);
        else
            newTower.loadTexture("img/map2/tower2.png", 191, 255);
    }
    else if (selectedMap == "Beach") {
        if (selectedTowerType == 0)
            newTower.loadTexture("img/map3/tower1.png", 128, 128);
        else
            newTower.loadTexture("img/map3/tower2.png", 128, 128);
    }
    else if (selectedMap == "Dungeon") {
        if (selectedTowerType == 0)
            newTower.loadTexture("img/map4/tower1.png", 128, 128);
        else
            newTower.loadTexture("img/map4/tower2.png", 128, 128);
    }
    towers.push_back(newTower);
    towerTypes.push_back(selectedTowerType);
    map.placeTower(selectedIndex); 
}

void GameManager::update(float deltaTime) {
    std::vector<cenemy*> allEnemies;
    for (auto group : enemyGroups) {
        auto alive = group->getAliveEnemies();
        allEnemies.insert(allEnemies.end(), alive.begin(), alive.end());
    }



    // Kiểm tra thua
    if (!isDefeated && !isVictory) {
        for (auto group : enemyGroups) {
            for (auto enemy : group->getAliveEnemies()) { // chỉ lấy enemy còn sống
                if (enemy->isFinished()) {                // và đã đi hết path
                    isDefeated = true;
                    isPaused = true; // dừng game
                    break;
                }
            }
            if (isDefeated) break; // thoát luôn nếu đã thua
        }
    }

    // Kiểm tra thắng
    if (!isDefeated && !isVictory && !isWaiting) {
        bool allSpawned = true;
        bool allDead = true;

        for (auto group : enemyGroups) {
            if (!group->allEnemiesSpawned()) {
                allSpawned = false;
                break;
            }
        }

        if (allSpawned) {
            for (auto group : enemyGroups) {
                if (!group->areAllEnemiesDead()) {
                    allDead = false;
                    break;
                }
            }
        }
        else {
            allDead = false;
        }

        if (allSpawned && allDead) {
            isVictory = true;
            isPaused = true;
            inventory.rewardVictory();
        }

    }

    if (!isWaiting) {
        for (auto& tower : towers) {
            auto newBullets = tower.update(deltaTime, allEnemies);
            bullets.insert(bullets.end(), newBullets.begin(), newBullets.end());
        }

        for (auto& bullet : bullets) {
            if (bullet.isActive()) bullet.update(deltaTime, allEnemies);
        }
    }

    if (isWaiting) {
        countdown -= deltaTime;
        if (countdown <= 0.f) isWaiting = false;
    }
    else {
        for (auto group : enemyGroups)
            group->update(deltaTime);
    }

    for (auto& bullet : bullets) {
        if (!bullet.isActive()) continue;
        for (auto group : enemyGroups) {
            for (auto enemy : group->getAliveEnemies()) {
                if (bullet.getBounds().intersects(enemy->getBounds())) {
                    enemy->takeDamage(bullet.getDamage());
                    bullet.deactivate();
                    break;
                }
            }
        }
    }

    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(), [](const cBullet& b) { return !b.isActive(); }),
        bullets.end()
    );
}

void GameManager::render() {
    window.clear();
    map.draw(window);

    this->coinSprite.setPosition(1100, 2);
    this->coinSprite.setScale(0.5f, 0.5f);
    this->tokenSprite.setScale(0.75f, 0.75f);
    this->tokenSprite.setPosition(1030, 3);
    this->coinText.setPosition(1140, 5);
    this->tokenText.setPosition(1070, 5);

    this->coinDraw();
    this->tokenDraw();

    if (isWaiting) {
        sf::Text countdownText;
        countdownText.setFont(font);
        countdownText.setCharacterSize(24);
        countdownText.setFillColor(sf::Color::Red);
        countdownText.setString("Enemies spawn in: " + std::to_string(static_cast<int>(countdown) + 1));
        countdownText.setPosition(450, 100);
        window.draw(countdownText);
    }
    else {
        sf::Text enemyCountText;
        enemyCountText.setFont(font);
        enemyCountText.setCharacterSize(20);
        enemyCountText.setFillColor(sf::Color::Red);
        enemyCountText.setPosition(10, 40);
        enemyCountText.setString("Enemies remain: " + std::to_string(getTotalAliveEnemies()));
        window.draw(enemyCountText);

        for (auto group : enemyGroups)
            group->draw(window);
    }

    window.draw(pauseBtn);

    for (auto& bullet : bullets) bullet.draw(window);
    for (auto& tower : towers) tower.draw(window);

    if (selectedIndex >= 0 && selectedIndex < towerPositions.size()) {
        sf::Vector2f tile = towerPositions[selectedIndex];
        selector.setPosition(tile.y * TILE_SIZE, tile.x * TILE_SIZE);
        window.draw(selector);
    }

    if (showTowerMenu) {
        towerDescription.setString(
            towerDescriptions[currentMapIndex][selectedTowerType]
        );
        if (selectedTowerType == 0) {
            if (unlockedTowersForMaps[currentMapIndex][0]) {
                window.draw(towerPopup1);
                towerDescription.setPosition(640, 360);
                window.draw(towerDescription);
            }
            else {
                window.draw(towerPopup1);
                window.draw(towerPopupLocked);
                towerDescription.setPosition(640, 360);
                window.draw(towerDescription);
            }
        }
        else {
            if (unlockedTowersForMaps[currentMapIndex][1]) {
                window.draw(towerPopup2);
                towerDescription.setPosition(640, 360); 
                towerDescription.setPosition(640, 360);
                window.draw(towerDescription);
            }
            else {
                window.draw(towerPopup2);
                window.draw(towerPopupLocked);
                towerDescription.setPosition(640, 360);
                window.draw(towerDescription);
            }
        }
    }


    if (isDefeated || isVictory) {
        if (isVictory) {
            map.resetTowers();
            window.draw(victoryPopup);
        }
        else {
            map.resetTowers();
            window.draw(defeatPopup);
        }

        sf::RectangleShape endSelector(sf::Vector2f(530, 50));
        endSelector.setFillColor(sf::Color::Transparent);
        endSelector.setOutlineColor(sf::Color::Yellow);
        endSelector.setOutlineThickness(3.f);

        sf::Vector2f replayPos(380, 440);
        sf::Vector2f backPos(380, 365);

        if (endgameSelectedIndex == 0)
            endSelector.setPosition(backPos);
        else
            endSelector.setPosition(replayPos);

        window.draw(endSelector);
    }


    if (showPausePopup) {
        window.draw(popupPause);
        // Đặt selector ở vị trí nút được chọn
        pauseSelector.setPosition(pauseButtonPositions[pauseSelectedIndex]);
        window.draw(pauseSelector);
    }

    if (showSettingsMenu) {
        int imageIndex = volumeLevel / 2;
        volumeSprite.setTexture(volumeTextures[imageIndex]);
        volumeSprite.setPosition(320, 150);
        window.draw(volumeSprite);
    }

    if (showInstruction) {
        window.draw(instructionSprite);
        backBtn.loadFromFile("img/menu/back.png", { 400, 220 });

        if (instructionPage > 0) {
            window.draw(leftBtnSprite);
            backBtn.draw(window);
        }
        if (instructionPage < 2) {
            window.draw(rightBtnSprite);
            backBtn.draw(window);
        }
    }

    if (showSaveMenu) {
        // Vẽ popup nền
        window.draw(saveLoadPopupSprite);

        // Vẽ highlight slot đang chọn
        sf::RectangleShape selector(sf::Vector2f(550, 50));
        selector.setFillColor(sf::Color::Transparent);
        selector.setOutlineColor(sf::Color::Yellow);
        selector.setOutlineThickness(3.f);

        // Toạ độ từng slot trong ảnh popup
        sf::Vector2f slotPositions[4] = {
            {370, 250},
            {370, 320},
            {370, 390},
            {370, 465}
        };
        selector.setPosition(slotPositions[saveSlotIndex]);
        window.draw(selector);
        for (int i = 0; i < 4; i++) {
            std::string filename = "save_slot_" + std::to_string(i + 1) + ".txt";
            std::ifstream file(filename);
            if (file) {
                std::string mapName;
                std::getline(file, mapName);
                std::string coinTokenLine;
                std::getline(file, coinTokenLine); // bỏ qua coin/token

                // Đọc tiếp phần cuối: previewPath
                std::string line, previewPath;
                while (std::getline(file, line)) {
                    previewPath = line; // dòng cuối
                }

                sf::Texture previewTexture;
                previewTexture.loadFromFile(previewPath);
                sf::Sprite previewSprite(previewTexture);
                previewSprite.setScale(1.13f, 1.13f);
                previewSprite.setPosition(372, 253 + i * 72); // tuỳ vị trí slot
                window.draw(previewSprite);
            }
        }
    }

    if (showSaveError) {
        window.draw(saveErrorSprite);
    }

    window.display();
}

int GameManager::getTotalAliveEnemies() {
    int count = 0;
    for (auto group : enemyGroups)
        count += group->getAliveEnemies().size();
    return count;
}

void GameManager::saveGame(int slot) {
    std::string filename = "save_slot_" + std::to_string(slot + 1) + ".txt";
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Không thể lưu slot " << slot + 1 << "\n";
        return;
    }

    // 1. Lưu map đang chơi
    file << selectedMap << "\n";

    // 2. Lưu coin & token
    file << inventory.getCoins() << " " << inventory.getTokens() << "\n";

    // 3. Lưu trạng thái game
    file << isWaiting << " " << countdown << " " << isPaused << " " << isVictory << " " << isDefeated << "\n";

    // 4. Lưu tower đã đặt
    file << towers.size() << "\n";
    for (int i = 0; i < towers.size(); i++) {
        sf::Vector2f pos = towers[i].getPosition();
        file << pos.x << " " << pos.y << " " << towerTypes[i] << "\n";
    }

    // 5. Lưu trạng thái enemy groups
    file << enemyGroups.size() << "\n";
    for (auto group : enemyGroups) {
        auto aliveEnemies = group->getAliveEnemies();
        file << aliveEnemies.size() << "\n"; // Số enemy còn sống
        for (auto enemy : aliveEnemies) {
            file << enemy->getPathIndex() << " " << enemy->getProgress() << " "
                << enemy->getHealth() << " " << enemy->getMaxHealth() << " "
                << enemy->isSpawned() << "\n";
        }
        // Lưu số enemy chưa spawn
        file << group->getRemainingEnemyCount() - aliveEnemies.size() << "\n";
    }

    // 6. Lưu ảnh preview map
    std::string previewPath;
    if (selectedMap == "Farm") previewPath = "img/menu/load/farm_load.png";
    else if (selectedMap == "Space") previewPath = "img/menu/load/space_load.png";
    else if (selectedMap == "Beach") previewPath = "img/menu/load/beach_load.png";
    else if (selectedMap == "Dungeon") previewPath = "img/menu/load/dungeon_load.png";
    file << previewPath << "\n";

    file.close();
}

void GameManager::loadGame(int slot) {
    std::string filename = "save_slot_" + std::to_string(slot + 1) + ".txt";
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Không thể load slot " << slot + 1 << "\n";
        return;
    }

    // Xóa trạng thái cũ
    towers.clear();
    bullets.clear();
    for (auto group : enemyGroups) delete group;
    enemyGroups.clear();
    map.resetTowers();

    // 1. Load map
    std::getline(file, selectedMap);
    selectedMap.erase(std::remove_if(selectedMap.begin(), selectedMap.end(), ::isspace), selectedMap.end());
    if (selectedMap == "Farm") currentMapIndex = 0;
    else if (selectedMap == "Space") currentMapIndex = 1;
    else if (selectedMap == "Beach") currentMapIndex = 2;
    else if (selectedMap == "Dungeon") currentMapIndex = 3;
    loadMapAndAssets(); // Tải map và tài nguyên

    // 2. Load coin & token
    int coins, tokens;
    file >> coins >> tokens;
    inventory.setCoins(coins);
    inventory.setTokens(tokens);

    // 3. Load trạng thái game
    file >> isWaiting >> countdown >> isPaused >> isVictory >> isDefeated;

    // 4. Load towers
    int towerCount;
    file >> towerCount;
    for (int i = 0; i < towerCount; i++) {
        float x, y;
        int type;
        file >> x >> y >> type;
        ctower t = createTowerByType(type, { x, y });
        placeTower(type, t);
    }

    // 5. Load enemy groups
    int groupCount;
    file >> groupCount;
    for (int i = 0; i < groupCount; i++) {
        cEnemyGroup* group = nullptr;
        // Tạo enemy group dựa trên map
        if (selectedMap == "Farm") {
            if (i == 0) {
                group = new cEnemyGroup(0, 100.f, 50.f); // Số lượng ban đầu = 0, sẽ set sau
                group->loadTextureForAll("img/map1/duck.png", 64, 4);
                group->loadPathForAll(pathFile);
                group->setScaleForAll(2.f, 2.f);
            }
            else if (i == 1) {
                group = new cEnemyGroup(0, 40.f, 100.f);
                group->loadTextureForAll("img/map1/cow.png", 200, 4);
                group->loadPathForAll(pathFile);
                group->setScaleForAll(0.5f, 0.5f);
                group->setSpawnDelay(2.5f);
                group->setStartDelay(5.f);
            }
            else if (i == 2) {
                group = new cEnemyGroup(0, 70.f, 70.f);
                group->loadTextureForAll("img/map1/sheep.png", 64, 4);
                group->loadPathForAll(pathFile);
                group->setScaleForAll(1.5f, 1.5f);
                group->setSpawnDelay(1.6f);
                group->setStartDelay(10.4f);
            }
        }
        else if (selectedMap == "Space") {
            if (i == 0) {
                group = new cEnemyGroup(0, 200.f, 60.f);
                group->loadTextureForAll("img/map2/belien.png", 64, 3);
                group->loadPathForAll(pathFile);
                group->setScaleForAll(1.f, 1.f);
            }
            else if (i == 1) {
                group = new cEnemyGroup(0, 200.f, 60.f);
                group->loadTextureForAll("img/map2/celien.png", 64, 3);
                group->loadPathForAll(pathFile);
            }
            else if (i == 2) {
                group = new cEnemyGroup(0, 200.f, 60.f);
                group->loadTextureForAll("img/map2/delien.png", 64, 3);
                group->loadPathForAll(pathFile);
            }
        }
        else if (selectedMap == "Beach") {
            if (i == 0) {
                group = new cEnemyGroup(0, 200.f, 60.f);
                group->loadTextureForAll("img/map3/fish.png", 64, 2);
                group->loadPathForAll(pathFile);
                group->setScaleForAll(2.f, 2.f);
            }
            else if (i == 1) {
                group = new cEnemyGroup(0, 200.f, 60.f);
                group->loadTextureForAll("img/map3/turtle.png", 64, 4);
                group->loadPathForAll(pathFile);
                group->setScaleForAll(2.f, 2.f);
            }
            else if (i == 2) {
                group = new cEnemyGroup(0, 200.f, 60.f);
                group->loadTextureForAll("img/map3/blobfish.png", 64, 2);
                group->loadPathForAll(pathFile);
                group->setScaleForAll(2.f, 2.f);
            }
        }
        else if (selectedMap == "Dungeon") {
            if (i == 0) {
                group = new cEnemyGroup(0, 50.f, 60.f);
                group->loadTextureForAll("img/map4/hollow.png", 64, 3);
                group->loadPathForAll(pathFile);
            }
            else if (i == 1) {
                group = new cEnemyGroup(0, 50.f, 60.f);
                group->loadTextureForAll("img/map4/demon.png", 64, 3);
                group->loadPathForAll(pathFile);
            }
            else if (i == 2) {
                group = new cEnemyGroup(0, 50.f, 60.f);
                group->loadTextureForAll("img/map4/ghost.png", 64, 3);
                group->loadPathForAll(pathFile);
            }
        }

        if (group) {
            // Load enemy đã spawn
            int aliveCount;
            file >> aliveCount;
            for (int j = 0; j < aliveCount; j++) {
                int pathIndex;
                float progress, health, maxHealth;
                bool spawned;
                file >> pathIndex >> progress >> health >> maxHealth >> spawned;

                cenemy* enemy = new cenemy(group->getHealth(), group->getSpeed(), maxHealth);
                enemy->loadTexture(group->getTexturePath(), group->getFrameSize(), group->getFrameCount());
                enemy->loadPathFromFile(pathFile);
                enemy->setScale(group->getScale().x, group->getScale().y);
                enemy->setPathIndex(pathIndex);
                enemy->setProgress(progress);
                enemy->setHealth(health);
                enemy->setSpawned(spawned);
                group->addEnemy(enemy);
            }

            // Load số enemy chưa spawn
            int unspawnedCount;
            file >> unspawnedCount;
            group->setRemainingEnemyCount(aliveCount + unspawnedCount); // Giả định có phương thức setRemainingEnemyCount
            enemyGroups.push_back(group);
        }
    }

    // 6. Bỏ qua previewPath (chỉ dùng cho giao diện)
    std::string previewPath;
    std::getline(file, previewPath);

    // 7. Reset các trạng thái bổ sung
    selectedIndex = 0;
    selectedTowerType = 0;
    showTowerMenu = false;
    showPausePopup = false;

    file.close();
}


void GameManager::unlockTower(int mapIndex, int towerType) {
    if (mapIndex >= 0 && mapIndex < unlockedTowersForMaps.size() &&
        towerType >= 0 && towerType < unlockedTowersForMaps[mapIndex].size()) {
        unlockedTowersForMaps[mapIndex][towerType] = true;
        inventory.addTower(towerType);
        saveUnlockState();
    }
}

int GameManager::getCurrentMapIndex() const {
    return currentMapIndex;
}

void GameManager::addCoin(int m) {
    inventory.addCoins(m);
}

void GameManager::saveUnlockState(const std::string& filename) {
    std::ofstream out(filename);
    if (!out.is_open()) return;

    for (const auto& mapTowers : unlockedTowersForMaps) {
        for (bool unlocked : mapTowers) {
            out << unlocked << " "; // ghi 0 hoặc 1
        }
        out << "\n";
    }
    out.close();
}

void GameManager::loadUnlockState(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) return; 

    for (auto& mapTowers : unlockedTowersForMaps) {
        for (size_t i = 0; i < mapTowers.size(); i++) {
            int val;
            if (in >> val) {
                mapTowers[i] = (val != 0);
            }
        }
    }
}



