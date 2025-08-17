#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "GameManager.h"
#include "EnemyGroup.h"
#include "SpinWheel.h"
#include "Map.h"
#include "Menu.h"
#include "Tower.h"
#include "Bullet.h"
#include "Button.h"
#include <iostream>
#include <algorithm>
#include <functional>

#include <chrono>
#include <ctime>
#include <filesystem>
namespace fs = std::filesystem;

std::string hashPassword(const std::string& password) {
    std::hash<std::string> hasher;
    return std::to_string(hasher(password));
}

void saveGame(const std::string& currentUser, int slotIndex, const std::string& selectedMap) {
    std::string folder = "saves/" + currentUser;
    if (!fs::exists(folder)) {
        fs::create_directories(folder);
    }

    std::string filePath = folder + "/save" + std::to_string(slotIndex + 1) + ".txt";
    std::ofstream saveFile(filePath);
    if (saveFile.is_open()) {
        saveFile << selectedMap << "\n";

        std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        char timeStr[26];
        ctime_s(timeStr, sizeof(timeStr), &now);
        saveFile << timeStr;

        saveFile.close();
    }
}

void drawLoadPopup(sf::RenderWindow& window, int loadSlotIndex) {
    // Selector vàng
    sf::RectangleShape selector(sf::Vector2f(550, 50));
    selector.setFillColor(sf::Color::Transparent);
    selector.setOutlineColor(sf::Color::Yellow);
    selector.setOutlineThickness(3.f);

    sf::Vector2f slotPositions[4] = {
        {370, 250}, {370, 320}, {370, 390}, {370, 465}
    };
    selector.setPosition(slotPositions[loadSlotIndex]);
    window.draw(selector);

    // Vẽ preview map nếu slot có dữ liệu
    for (int i = 0; i < 4; i++) {
        std::string filename = "save_slot_" + std::to_string(i + 1) + ".txt";
        std::ifstream file(filename);
        if (file) {
            std::string mapName;
            std::getline(file, mapName);

            // Bỏ qua coin/token
            std::string temp;
            std::getline(file, temp);

            // Đọc dòng cuối: previewPath
            std::string line, previewPath;
            while (std::getline(file, line)) {
                if (!line.empty()) previewPath = line;
            }

            sf::Texture previewTexture;
            if (previewTexture.loadFromFile(previewPath)) {
                sf::Sprite preview(previewTexture);
                preview.setPosition(372, 259 + i * 72); // tuỳ vị trí slot
                preview.setScale(1.13f, 1.13f);
                window.draw(preview);
            }
        }
    }
}


#define MAP_ROWS 12
#define MAP_COLS 20
#define TILE_SIZE 64

std::vector<cenemy*> getAliveEnemies(const std::vector<cenemy*>& enemies) {
    std::vector<cenemy*> alive;
    for (auto* e : enemies) {
        if (!e->isDead()) alive.push_back(e);
    }
    return alive;
}

void updateMenuButtons(std::vector<Button*>& menuButtons, bool isLoggedIn, Button& newGameBtn, Button& loadBtn, Button& settingBtn, Button& quitBtn, Button& loginBtn, Button& signupBtn, Button& logoutBtn, Button& instructionBtn, Button& spinBtn) {
    menuButtons.clear();
    menuButtons = { &newGameBtn, &loadBtn, &settingBtn, &quitBtn };

    if (!isLoggedIn) {
        menuButtons.push_back(&loginBtn);
        menuButtons.push_back(&signupBtn);
    }
    else {
        menuButtons.push_back(&logoutBtn);
    }
    menuButtons.push_back(&instructionBtn);
    menuButtons.push_back(&spinBtn);
}


int main() {

    sf::RenderWindow window(sf::VideoMode(1280, 720), "Tower Defense - Menu");
    //THEM5
    int loadErrorIndex = 0; // 0 = Resumechat
    int selectedLoadSlot = -1; // -1: chưa chọn
    int loadSlotIndex = 0;
    /////////////////////////////////
    sf::Texture backpackTextures[4];
    sf::Sprite backpackSprite;
    bool showBackpackPopup = false;
    int backpackPage = 0;
    sf::Clock backpackPageClock;
    float backpackPageDelay = 0.3f;

    for (int i = 0; i < 4; i++) {
        std::string path = "img/spin/inventory/towerList" + std::to_string(i + 1) + ".png";
        if (!backpackTextures[i].loadFromFile(path)) {
            std::cerr << "Failed to load " << path << "\n";
        }
    }
    backpackSprite.setTexture(backpackTextures[0]);
    backpackSprite.setPosition(330, 160);


    std::vector<bool> unlockedMaps = { true, false, false, false }; // Farm mở sẵn
    sf::Texture lockMapTexture;
    sf::Sprite lockMapSprite;

    lockMapTexture.loadFromFile("img/menu/lock_map.png");
    lockMapSprite.setTexture(lockMapTexture);
    lockMapSprite.setPosition(475, 300);

    sf::Texture unlockedTextureType1;
    sf::Texture unlockedTextureType2;
    sf::Sprite unlockedType1;
    sf::Sprite unlockedType2;
    sf::Texture lockedTexture;
    sf::Sprite locked;

    unlockedTextureType1.loadFromFile("img/spin/inventory/unlocked.png");
    unlockedTextureType2.loadFromFile("img/spin/inventory/unlocked.png");
    lockedTexture.loadFromFile("img/spin/inventory/locked.png");

    unlockedType1.setTexture(unlockedTextureType1);
    unlockedType2.setTexture(unlockedTextureType2);
    locked.setTexture(lockedTexture);

    // THEM7
    SpinWheel spinWheel;
    bool showSpin = false;
    spinWheel.loadAssets();

    sf::Texture left2BtnTexture, right2BtnTexture;
    sf::Sprite left2BtnSprite, right2BtnSprite;
    if (!left2BtnTexture.loadFromFile("img/menu/left.png") ||
        !right2BtnTexture.loadFromFile("img/menu/right.png")) {
        std::cerr << "Khong the load nut chuyen trang\n";
    }
    left2BtnSprite.setTexture(left2BtnTexture);
    right2BtnSprite.setTexture(right2BtnTexture);
    left2BtnSprite.setScale(2.5f, 2.5f);
    right2BtnSprite.setScale(2.5f, 2.5f);
    left2BtnSprite.setPosition(350, 350);  // góc trái instruction
    right2BtnSprite.setPosition(810, 350); // góc phải instruction

    //----
    // Instruction - THEM1
    bool showInstruction = false;
    int instructionPage = 0;

    sf::Texture instructionTextures[3], leftBtnTexture, rightBtnTexture;
    sf::Sprite instructionSprite, leftBtnSprite, rightBtnSprite;

    for (int i = 0; i < 3; ++i) {
        std::string path = "img/menu/instruction_" + std::to_string(i + 1) + ".png";
        if (!instructionTextures[i].loadFromFile(path)) {
            std::cerr << "Khong the load " << path << "\n";
            return -1;
        }
    }
    instructionSprite.setTexture(instructionTextures[0]);
    instructionSprite.setPosition(380, 70); // điều chỉnh theo vị trí mong muốn

    if (!leftBtnTexture.loadFromFile("img/menu/left.png") ||
        !rightBtnTexture.loadFromFile("img/menu/right.png")) {
        std::cerr << "Khong the load nut chuyen trang instruction\n";
        return -1;
    }
    leftBtnSprite.setTexture(leftBtnTexture);
    rightBtnSprite.setTexture(rightBtnTexture);
    leftBtnSprite.setPosition(400, 490);  // góc trái instruction
    rightBtnSprite.setPosition(910, 490); // góc phải instruction


    // THEM VAO
    window.setFramerateLimit(60);
    bool readyToStartGame = false;

    std::string selectedMap;

    sf::Music backgroundMusic;
    if (!backgroundMusic.openFromFile("sound/Haggstrom-C418-6737331.ogg")) {
        std::cerr << "Khong the mo file nhac nen.\n";
        return -1;
    }
    backgroundMusic.setLoop(true);
    backgroundMusic.setVolume(50);
    backgroundMusic.play();

    sf::Font font;
    if (!font.loadFromFile("Pixel Sans Serif.ttf")) {
        std::cerr << "Khong the load font.\n";
        return -1;
    }

    std::string signupUsername = "", signupPassword = "", confirmPassword = "";
    sf::Text signupUsernameText, signupPasswordText, confirmPasswordText;
    int signupFieldIndex = 0; // 0: username, 1: password, 2: confirm

    signupUsernameText.setFont(font);
    signupUsernameText.setCharacterSize(28);
    signupUsernameText.setFillColor(sf::Color::Black);
    signupUsernameText.setPosition(535, 265);

    signupPasswordText.setFont(font);
    signupPasswordText.setCharacterSize(28);
    signupPasswordText.setFillColor(sf::Color::Black);
    signupPasswordText.setPosition(535, 315);

    confirmPasswordText.setFont(font);
    confirmPasswordText.setCharacterSize(28);
    confirmPasswordText.setFillColor(sf::Color::Black);
    confirmPasswordText.setPosition(660, 360);

    std::string* currentInput = nullptr;

    std::string usernameInput = "", passwordInput = "";
    sf::Text usernameText, passwordText;
    bool isTypingUsername = true; // true: đang gõ username, false: password

    usernameText.setFont(font);
    usernameText.setCharacterSize(28);
    usernameText.setFillColor(sf::Color::Black);
    usernameText.setPosition(535, 265); // vị trí phù hợp với ô username

    passwordText.setFont(font);
    passwordText.setCharacterSize(28);
    passwordText.setFillColor(sf::Color::Black);
    passwordText.setPosition(535, 315); // vị trí phù hợp với ô password


    sf::Texture backgroundTexture, cancelBtnTexture, quitBtnTexture, confirmTexture;
    if (!backgroundTexture.loadFromFile("img/menu/menu_background.png") ||
        !cancelBtnTexture.loadFromFile("img/menu/cancel.png") ||
        !quitBtnTexture.loadFromFile("img/menu/quit.png") ||
        !confirmTexture.loadFromFile("img/menu/popup_quit.png")) {
        std::cerr << "Khong the load anh giao dien!\n";
        return -1;
    }

    bool isLoggedIn = false;
    std::string currentUser;


    bool showSignupPopup = false;
    sf::Texture signupPopupTexture;
    sf::Sprite signupPopupSprite;

    if (!signupPopupTexture.loadFromFile("img/menu/pop-up_signup.png")) {
        std::cerr << "Không thể load pop-up_signup.png\n";
        return -1;
    }
    signupPopupSprite.setTexture(signupPopupTexture);
    signupPopupSprite.setPosition(320, 150);


    bool showLoginPopup = false;
    sf::Texture loginPopupTexture;
    sf::Sprite loginPopupSprite;

    if (!loginPopupTexture.loadFromFile("img/menu/pop-up_login.png")) {
        std::cerr << "Không thể load pop-up_login.png\n";
        return -1;
    }
    loginPopupSprite.setTexture(loginPopupTexture);
    loginPopupSprite.setPosition(320, 150);  

    bool showLogoutConfirm = false;
    int logoutConfirmIndex = 0; // 0 = Cancel, 1 = Logout

    sf::Sprite logoutConfirmSprite(confirmTexture);
    logoutConfirmSprite.setPosition(320, 150);

    sf::Texture mapFrameTexture1, mapFrameTexture2, mapFrameTexture3, mapFrameTexture4;
    if (!mapFrameTexture1.loadFromFile("img/menu/popup new game (map 1 - farm).png") ||
        !mapFrameTexture2.loadFromFile("img/menu/popup new game (map 2 - space).png") || 
        !mapFrameTexture3.loadFromFile("img/menu/popup new game (map 3 - beach).png") ||
        !mapFrameTexture4.loadFromFile("img/menu/popup new game (map 4 - dungeon).png")) {
        std::cerr << "Khong the load anh giao dien map menu!\n";
        return -1;
    }

    sf::Sprite backgroundSprite(backgroundTexture);
    sf::Sprite cancelBtnSprite(cancelBtnTexture), quitBtnSprite(quitBtnTexture);
    sf::Sprite confirmSprite(confirmTexture);
    confirmSprite.setPosition(320, 150);
    cancelBtnSprite.setScale(1.44f, 1.4f);
    quitBtnSprite.setScale(1.44f, 1.4f);
    cancelBtnSprite.setPosition(503, 325);
    quitBtnSprite.setPosition(503, 420);

    sf::Sprite frameSprite1(mapFrameTexture1);
    sf::Sprite frameSprite2(mapFrameTexture2);
    frameSprite1.setPosition(320, 150);
    frameSprite2.setPosition(320, 150);
    sf::Sprite frameSprite3(mapFrameTexture3);
    sf::Sprite frameSprite4(mapFrameTexture4);
    frameSprite3.setPosition(320, 150);
    frameSprite4.setPosition(320, 150);

    Button newGameBtn, loadBtn, settingBtn, quitBtn;
    Button backBtn;
    int signupMenuIndex = 0; // 0 = chưa chọn, 1 = focus nút mũi tên
    int loginMenuIndex = 0; // 0 = chưa chọn, 1 = focus nút mũi tên

    bool showSignupErrorPopup = false;
    bool showLoginErrorPopup = false;

    sf::Texture signupErrorTexture, loginErrorTexture;
    sf::Sprite signupErrorSprite, loginErrorSprite;

    signupErrorTexture.loadFromFile("img/menu/signup - sai.png"); 
    signupErrorSprite.setTexture(signupErrorTexture);
    signupErrorSprite.setPosition(320, 150);

    loginErrorTexture.loadFromFile("img/menu/login - sai.png");
    loginErrorSprite.setTexture(loginErrorTexture);
    loginErrorSprite.setPosition(320, 150);

    bool showRewardPopup = false;
    bool canSpin = true;
    Button spinBtn;
    spinBtn.loadFromFile("img/spin/spin_button.png", { 1200, 30 }); // đặt vị trí phù hợp

    //THEM1
    Button instructionBtn;
    instructionBtn.loadFromFile("img/menu/ask.png", { 1200, 70 }); // đặt vị trí phù hợp

    Button loginBtn, signupBtn, logoutBtn;

    logoutBtn.loadFromFile("img/menu/logout.png", { 1130, 670 });
    loginBtn.loadFromFile("img/menu/login.png", { 1130, 630 });
    signupBtn.loadFromFile("img/menu/signup.png", { 1130, 670 });
    backBtn.loadFromFile("img/menu/back.png", { 350, 200 });
    newGameBtn.loadFromFile("img/menu/newgame.png", { 450, 300 });
    loadBtn.loadFromFile("img/menu/load.png", { 700, 300 });
    settingBtn.loadFromFile("img/menu/setting.png", { 450, 380 });
    quitBtn.loadFromFile("img/menu/quit.png", { 700, 380 });

    std::vector<Button*> menuButtons = { &newGameBtn, &loadBtn, &settingBtn, &quitBtn, &loginBtn, &signupBtn, &instructionBtn, &spinBtn };

    std::vector<Button*> instructionButtons = { &backBtn };
    std::vector<Button*> spinButtons = { &backBtn };

    int mainMenuIndex = 0, mapIndex = 0, quitConfirmIndex = 0, settingsIndex = 0;
    bool showMainMenu = true, showMapMenu = false, showQuitConfirm = false, showSettingsMenu = false;

    int volumeLevel = 10; // 0 to 10
    const float volumeMap[6] = { 0.f, 20.f, 40.f, 60.f, 80.f, 100.f };

    sf::Texture volumeTextures[6];
    sf::Sprite volumeSprite;
    for (int i = 0; i < 6; ++i) {
        std::string path = "img/menu/settings_volume" + std::to_string(i) + ".png";
        if (!volumeTextures[i].loadFromFile(path)) {
            std::cerr << "Khong the load " << path << "\n";
            return -1;
        }
    }

    bool showLoadPopup = false;
    bool showLoadErrorPopup = false;
    int loadIndex = 0; // Chọn slot 0-3

    sf::Texture loadPopupTexture, loadErrorTexture, saveSlotTexture;
    sf::Sprite loadPopupSprite, loadErrorSprite, saveSlotSprite[4];

    if (!loadPopupTexture.loadFromFile("img/menu/load/pop-up load.png") ||
        !loadErrorTexture.loadFromFile("img/menu/resume/save game - ko dc.png") ||
        !saveSlotTexture.loadFromFile("img/menu/load/farm_load.PNG")) {
        std::cerr << "Không thể load ảnh load game!\n";
        return -1;
    }

    loadPopupSprite.setTexture(loadPopupTexture);
    loadPopupSprite.setPosition(320, 150);

    loadErrorSprite.setTexture(loadErrorTexture);
    loadErrorSprite.setPosition(320, 150);

    GameManager gameManager(window);

    spinWheel.setGameManager(&gameManager);

    sf::Texture logoutPopupTexture;
    sf::Sprite logoutPopupSprite;

    if (!logoutPopupTexture.loadFromFile("img/menu/pop-up_logout.png")) {
        std::cerr << "Không thể load popup_logout.png\n";
        return -1;
    }
    logoutPopupSprite.setTexture(logoutPopupTexture);
    logoutPopupSprite.setPosition(320, 150);


    float countdown = 10.0f; // thời gian delay ban đầu
    bool isWaiting = true;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (mainMenuIndex >= menuButtons.size()) {
                mainMenuIndex = 0;
            }

            if (event.type == sf::Event::TextEntered && (showLoginPopup || showSignupPopup || showLoginErrorPopup || showSignupErrorPopup)) {

                char ch = static_cast<char>(event.text.unicode);

                // Cho phép chữ thường a-z và số 0-9
                auto isValidChar = [](char c) {
                    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
                    };

                if (showSignupPopup) {
                    if (event.text.unicode < 128 && std::isprint(ch)) {
                        if (signupFieldIndex == 0 && signupUsername.length() < 12 && isValidChar(ch))
                            signupUsername += ch;
                        else if (signupFieldIndex == 1 && signupPassword.length() < 20)
                            signupPassword += ch;
                        else if (signupFieldIndex == 2 && confirmPassword.length() < 20)
                            confirmPassword += ch;
                    }
                    else if (event.text.unicode == 8) { // Backspace
                        if (signupFieldIndex == 0 && !signupUsername.empty())
                            signupUsername.pop_back();
                        else if (signupFieldIndex == 1 && !signupPassword.empty())
                            signupPassword.pop_back();
                        else if (signupFieldIndex == 2 && !confirmPassword.empty())
                            confirmPassword.pop_back();
                    }

                    signupUsernameText.setString(signupUsername);
                    signupPasswordText.setString(signupPassword);
                    confirmPasswordText.setString(confirmPassword);
                }

                if (showLoginPopup || showLoginErrorPopup) {
                    if (event.text.unicode < 128 && std::isprint(ch)) {
                        if (isTypingUsername && usernameInput.size() < 12 && isValidChar(ch)) {
                            usernameInput += ch;
                        }
                        else if (!isTypingUsername && passwordInput.size() < 20) {
                            passwordInput += ch;
                        }
                    }
                    else if (event.text.unicode == 8) { // Backspace
                        if (isTypingUsername && !usernameInput.empty()) {
                            usernameInput.pop_back();
                        }
                        else if (!isTypingUsername && !passwordInput.empty()) {
                            passwordInput.pop_back();
                        }
                    }

                    usernameText.setString(usernameInput);
                    passwordText.setString(passwordInput);
                }
            }


            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (spinWheel.showRewardPopup && event.key.code == sf::Keyboard::Enter) {
                    spinWheel.showRewardPopup = false;
                }
                if (showRewardPopup) {
                    if (event.key.code == sf::Keyboard::Enter) {
                        showRewardPopup = false;
                        // Cộng coin hoặc thêm vật phẩm vào balo ở đây
                    }
                }
                if (spinWheel.isNoTokenPopupVisible()) {
                    if (event.key.code == sf::Keyboard::Enter) {
                        spinWheel.closeNoTokenPopup();
                    }
                }
                else {
                    if (event.key.code == sf::Keyboard::Space) {
                        if (!spinWheel.isSpinningNow()) {
                            if (gameManager.getSpinTokens() > 0) {
                                gameManager.useSpinToken();
                                spinWheel.startSpin();
                            }
                            else {
                                spinWheel.triggerNoTokenPopup();
                            }
                        }
                    }
                }
                if (showSpin && event.key.code == sf::Keyboard::Space && canSpin && !spinWheel.isSpinningNow()) {
                    if (!spinWheel.isSpinningNow() && gameManager.useSpinToken()) {
                        spinWheel.startSpin();
                    }
                }
                else if (showSpin && event.key.code == sf::Keyboard::B) {
                    showBackpackPopup = !showBackpackPopup;
                    backpackPage = 0;
                    backpackSprite.setTexture(backpackTextures[backpackPage]);
                }
                else if (showSpin && event.key.code == sf::Keyboard::Enter && showRewardPopup) {
                    showRewardPopup = false;
                    canSpin = true;
                }
                if (showSpin && event.key.code == sf::Keyboard::Escape) {
                    if (!spinWheel.isSpinningNow()) {
                        showSpin = false;
                        showMainMenu = true;
                        mainMenuIndex = 7;
                    }
                    continue;
                }

                if (showSignupErrorPopup || showLoginErrorPopup) {
                    if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Escape) {
                        showSignupErrorPopup = false;
                        showLoginErrorPopup = false;
                    }

                }
                if (event.key.code == sf::Keyboard::Escape) {
                    if (showSpin) {
                        showSpin = false;
                        showMainMenu = true;
                        mainMenuIndex = 0;
                    }
                    else if (showInstruction) {
                        showInstruction = false;
                        showMainMenu = true;
                        mainMenuIndex = 0;
                    }
                    else if (showSignupPopup || showSignupErrorPopup) {
                        showSignupPopup = false;
                        showMainMenu = true;
                        signupUsername.clear();
                        signupPassword.clear();
                        confirmPassword.clear();
                        signupUsernameText.setString("");
                        signupPasswordText.setString("");
                        confirmPasswordText.setString("");
                    }
                    else if (showLoginPopup || showLoginErrorPopup) {
                        showLoginPopup = false;
                        showMainMenu = true;
                        usernameInput.clear();
                        passwordInput.clear();
                        usernameText.setString("");
                        passwordText.setString("");
                    }
                    else if (showSettingsMenu) {
                        showSettingsMenu = false;
                        showMainMenu = true;
                    }
                    else if (showMapMenu) {
                        showMapMenu = false;
                        showMainMenu = true;
                    }
                    else if (showQuitConfirm) {
                        showQuitConfirm = false;
                    }
                    else {
                        window.close(); // chỉ tắt game khi không ở bất kỳ popup/menu nào
                    }
                }

                if (event.key.code == sf::Keyboard::Tab) {
                    if (showLoginPopup || showLoginErrorPopup)
                        isTypingUsername = !isTypingUsername;
                    else if (showSignupPopup || showSignupErrorPopup)
                        signupFieldIndex = (signupFieldIndex + 1) % 3;
                }

                if (showSignupPopup) {
                    if (event.key.code == sf::Keyboard::Up) {
                        signupMenuIndex = 1; // Focus vào nút mũi tên quay lại
                    }
                    else if (event.key.code == sf::Keyboard::Down) {
                        signupMenuIndex = 0; // Quay lại input field
                    }
                    if (event.key.code == sf::Keyboard::Enter) {
                        if (signupMenuIndex == 1) {
                            // Nhấn Enter khi đang focus nút back
                            showSignupPopup = false;
                            showMainMenu = true;
                            selectedMap.clear();
                            readyToStartGame = false;

                            showSettingsMenu = false;

                            // Reset
                            signupUsername.clear();
                            signupPassword.clear();
                            confirmPassword.clear();
                            signupUsernameText.setString("");
                            signupPasswordText.setString("");
                            confirmPasswordText.setString("");

                            updateMenuButtons(menuButtons, isLoggedIn, newGameBtn, loadBtn, settingBtn, quitBtn, loginBtn, signupBtn, logoutBtn, instructionBtn, spinBtn);
                            mainMenuIndex = 0;
                        }
                        else {
                            // Kiểm tra điều kiện đăng ký
                            auto isValidChar = [](char c) {
                                return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
                                };
                            auto isValidInput = [&](const std::string& str) {
                                if (str.length() < 6 || str.length() > 12) return false;
                                return std::all_of(str.begin(), str.end(), isValidChar);
                                };
                            if (isValidInput(signupUsername) && isValidInput(signupPassword) && signupPassword == confirmPassword) {
                                std::ifstream infile("accounts.txt");
                                std::string existingUser, dummyPass;
                                bool exists = false;
                                while (infile >> existingUser >> dummyPass) {
                                    if (existingUser == signupUsername) {
                                        exists = true;
                                        break;
                                    }
                                }
                                infile.close();

                                // Trường hợp nhấn Enter để ĐĂNG KÝ
                                if (!exists) {
                                    std::ofstream out("accounts.txt", std::ios::app);
                                    out << signupUsername << " " << std::hash<std::string>{}(signupPassword) << "\n";
                                    out.close();

                                    isLoggedIn = true;
                                    showSignupPopup = false;
                                    showMainMenu = true;
                                    selectedMap.clear();
                                    readyToStartGame = false;

                                    // Reset
                                    signupUsername.clear();
                                    signupPassword.clear();
                                    confirmPassword.clear();
                                    signupUsernameText.setString("");
                                    signupPasswordText.setString("");
                                    confirmPasswordText.setString("");

                                    updateMenuButtons(menuButtons, isLoggedIn, newGameBtn, loadBtn, settingBtn, quitBtn, loginBtn, signupBtn, logoutBtn, instructionBtn, spinBtn);
                                    mainMenuIndex = 0;
                                }
                                else {
                                    showSignupErrorPopup = true; // Username đã tồn tại
                                }
                            }
                            else {
                                showSignupErrorPopup = true;
                            }
                        }
                    }
                }

                if (showLoginPopup) {
                    if (event.key.code == sf::Keyboard::Up) {
                        loginMenuIndex = 1; // Focus vào nút mũi tên quay lại
                    }
                    else if (event.key.code == sf::Keyboard::Down) {
                        loginMenuIndex = 0; // Quay lại input field
                    }
                    else if (event.key.code == sf::Keyboard::Enter) {
                        if (loginMenuIndex == 1) {
                            // Nhấn Enter khi đang focus nút mũi tên
                            showLoginPopup = false;
                            showMainMenu = true;
                            showSettingsMenu = false; // cần reset để không quay về setting

                            // Reset input
                            usernameInput.clear();
                            passwordInput.clear();
                            usernameText.setString("");
                            passwordText.setString("");

                            loginMenuIndex = 0;
                            isTypingUsername = true;
                        }
                        else {
                            std::ifstream infile("accounts.txt");
                            std::string fileUser, filePassHash;
                            bool loginSuccess = false;

                            while (infile >> fileUser >> filePassHash) {
                                if (fileUser == usernameInput && filePassHash == hashPassword(passwordInput)) {
                                    loginSuccess = true;
                                    break;
                                }
                            }
                            infile.close();

                            if (loginSuccess) {
                                gameManager.setLoginStatus(true);
                                showLoginPopup = false;
                                showMainMenu = true;
                                selectedMap.clear();
                                readyToStartGame = false;

                                isLoggedIn = true;
                                currentUser = usernameInput;

                                showLoginPopup = false;
                                showMainMenu = true;

                                usernameInput.clear();
                                passwordInput.clear();
                                usernameText.setString("");
                                passwordText.setString("");

                                updateMenuButtons(menuButtons, isLoggedIn, newGameBtn, loadBtn, settingBtn, quitBtn, loginBtn, signupBtn, logoutBtn, instructionBtn, spinBtn);
                                mainMenuIndex = 0; // reset lại
                            }
                            else {
                                showLoginErrorPopup = true;
                            }
                        }
                    }
                }
       
                else if (showLogoutConfirm) {
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::Down)
                        logoutConfirmIndex = 1 - logoutConfirmIndex;
                    else if (event.key.code == sf::Keyboard::Enter) {
                        if (logoutConfirmIndex == 0) { // Cancel
                            showLogoutConfirm = false;
                            // THEM1
                            showMainMenu = true;
                            mainMenuIndex = 0; // reset lại
                        }
                        else { // Logout
                            isLoggedIn = false;
                            currentUser.clear(); // clear user hiện tại nếu cần
                            updateMenuButtons(menuButtons, isLoggedIn, newGameBtn, loadBtn, settingBtn, quitBtn, loginBtn, signupBtn, logoutBtn, instructionBtn, spinBtn);
                            mainMenuIndex = 0;
                            showLogoutConfirm = false;
                        }
                    }
                }

                if (showQuitConfirm) {
                    if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::Down)
                        quitConfirmIndex = 1 - quitConfirmIndex;
                    else if (event.key.code == sf::Keyboard::Enter) {
                        if (quitConfirmIndex == 0) {
                            showQuitConfirm = false;
                            showMainMenu = true;
                            mainMenuIndex = 0; // reset lại
                            selectedMap.clear();
                        }
                        else {
                            window.close();
                        }
                    }
                }

                if (showSpin) {
                    if (event.key.code == sf::Keyboard::Escape) {
                        showSpin = false;
                        showMainMenu = true;
                        mainMenuIndex = 0;
                    }
                }

                if (showBackpackPopup && event.type == sf::Event::KeyPressed) {
                    if (backpackPageClock.getElapsedTime().asSeconds() >= backpackPageDelay) {
                        if (event.key.code == sf::Keyboard::Right && backpackPage < 3) {
                            backpackPage++;
                            backpackSprite.setTexture(backpackTextures[backpackPage]);
                            backpackPageClock.restart();
                        }
                        else if (event.key.code == sf::Keyboard::Left && backpackPage > 0) {
                            backpackPage--;
                            backpackSprite.setTexture(backpackTextures[backpackPage]);
                            backpackPageClock.restart();
                        }
                    }
                    if (event.key.code == sf::Keyboard::Escape) {
                        showBackpackPopup = false;
                    }
                }


                //THEM1
                if (showInstruction) {
                    if (event.key.code == sf::Keyboard::Left && instructionPage > 0) {
                        instructionPage--;
                        instructionSprite.setTexture(instructionTextures[instructionPage]);
                    }
                    else if (event.key.code == sf::Keyboard::Right && instructionPage < 2) {
                        instructionPage++;
                        instructionSprite.setTexture(instructionTextures[instructionPage]);
                    }
                    else if (event.key.code == sf::Keyboard::Escape) {
                        showInstruction = false;
                        showMainMenu = true;
                        mainMenuIndex = 0;
                    }
                }

                else if (showSettingsMenu) {
                    if (event.key.code == sf::Keyboard::Up && settingsIndex > 0)
                        settingsIndex--;
                    else if (event.key.code == sf::Keyboard::Down && settingsIndex < 1 - 1)
                        settingsIndex++;
                    else if (event.key.code == sf::Keyboard::Enter) {
                        
                    }
                    else if (event.key.code == sf::Keyboard::Left && volumeLevel > 0) {
                        volumeLevel -= 2;
                        volumeLevel = std::max(0, volumeLevel);
                        int index = volumeLevel / 2;
                        if (volumeLevel == 0) {
                            backgroundMusic.stop();
                        }
                        else {
                            if (backgroundMusic.getStatus() != sf::Music::Playing)
                                backgroundMusic.play();
                        }
                        backgroundMusic.setVolume(volumeMap[index]);
                    }
                    else if (event.key.code == sf::Keyboard::Right && volumeLevel < 10) {
                        volumeLevel += 2;
                        volumeLevel = std::min(10, volumeLevel);
                        int index = volumeLevel / 2;
                        if (backgroundMusic.getStatus() != sf::Music::Playing)
                            backgroundMusic.play();
                        backgroundMusic.setVolume(volumeMap[index]);
                    }

                }

                if (showLoadPopup) {
                    if (event.type == sf::Event::KeyPressed) {
                        if (event.key.code == sf::Keyboard::Up) {
                            loadSlotIndex = (loadSlotIndex - 1 + 4) % 4;
                        }
                        else if (event.key.code == sf::Keyboard::Down) {
                            loadSlotIndex = (loadSlotIndex + 1) % 4;
                        }
                        else if (event.key.code == sf::Keyboard::Enter) {
                            gameManager.loadGame(loadSlotIndex);
                            showLoadPopup = false;
                            showMainMenu = false;

                            // Đảm bảo selectedMap được set từ loaded game
                            selectedMap = gameManager.getSelectedMap(); // Cần thêm hàm này vào GameManager
                            readyToStartGame = true;
                        }
                        else if (event.key.code == sf::Keyboard::Escape) {
                            showLoadPopup = false;
                        }
                        continue;
                    }
                }

                if (showLoadErrorPopup) {
                    if (event.key.code == sf::Keyboard::Up) {
                        loadErrorIndex = (loadErrorIndex + 3) % 4; // vòng lên
                    }
                    else if (event.key.code == sf::Keyboard::Down) {
                        loadErrorIndex = (loadErrorIndex + 1) % 4; // vòng xuống
                    }
                    else if (event.key.code == sf::Keyboard::Enter) {
                        if (loadErrorIndex == 0) { // ?
                            showInstruction = true;
                            showLoadErrorPopup = false;
                        }
                        else if (loadErrorIndex == 1) { // Resume
                            showLoadErrorPopup = false;
                            showMainMenu = true;
                            mainMenuIndex = 0;
                        }
                        else if (loadErrorIndex == 2) { // Login
                            showLoginPopup = true;
                            showLoadErrorPopup = false;
                        }
                        else if (loadErrorIndex == 3) { // Signup
                            showSignupPopup = true;
                            showLoadErrorPopup = false;
                        }
                    }
                    else if (event.key.code == sf::Keyboard::Escape) {
                        showLoadErrorPopup = false;
                        showMainMenu = true;
                        mainMenuIndex = 0;
                    }

                    continue;
                }

                if (showMainMenu && !showLoadErrorPopup && !showLoginPopup && !showSignupPopup && !showInstruction && !showSettingsMenu && !showQuitConfirm && !showLogoutConfirm) {


                    if (event.key.code == sf::Keyboard::Up) {
                        switch (mainMenuIndex) {
                        case 7: mainMenuIndex = 5; break; // spin → signup
                        case 6: mainMenuIndex = 7; break; // instruction → spin
                        case 0: case 1: mainMenuIndex = 6; break; // newgame/load → instruction
                        case 2: case 3: mainMenuIndex = 0; break; // setting/quit → newgame
                        case 4: case 5: mainMenuIndex = 2; break; // login/signup → setting
                        }
                        break;
                    }



                    if (event.key.code == sf::Keyboard::Down) {
                        switch (mainMenuIndex) {
                            //THEM6
                        case 7: mainMenuIndex = 6; break; // spin → instruction
                        case 6: mainMenuIndex = 0; break; // instruction → newgame
                        case 0: case 1: mainMenuIndex = 2; break; // newgame/load → setting
                        case 2: case 3: mainMenuIndex = 4; break; // setting/quit → login
                        case 4: case 5: mainMenuIndex = 7; break; // login/signup → spin
                        }
                        break;
                    }



                    else if (event.key.code == sf::Keyboard::Left) {
                        if (mainMenuIndex % 2 == 1) mainMenuIndex -= 1;
                    }
                    else if (event.key.code == sf::Keyboard::Right) {
                        if (mainMenuIndex % 2 == 0 && mainMenuIndex + 1 < 4) mainMenuIndex += 1;
                    }

                    else if (event.key.code == sf::Keyboard::Enter) {
                        if (menuButtons[mainMenuIndex] == &newGameBtn) {
                            showMainMenu = false;
                            showMapMenu = true;
                        }
                        else if (menuButtons[mainMenuIndex] == &quitBtn) {
                            showQuitConfirm = true;
                            quitConfirmIndex = 0;
                        }
                        else if (menuButtons[mainMenuIndex] == &settingBtn) {
                            showMainMenu = false;
                            showSettingsMenu = true;
                        }
                        else if (menuButtons[mainMenuIndex] == &loginBtn) {
                            showLoginPopup = true;
                            showSignupPopup = false; // đóng signup popup nếu đang mở
                        }
                        else if (menuButtons[mainMenuIndex] == &signupBtn) {
                            showSignupPopup = true;
                            showLoginPopup = false; // đóng login popup nếu đang mở
                        }
                        else if (menuButtons[mainMenuIndex] == &logoutBtn) {
                            showLogoutConfirm = true;
                            logoutConfirmIndex = 0;
                        }
                        // THEM6
                        else if (menuButtons[mainMenuIndex] == &spinBtn) {
                            showSpin = true;
                            showMainMenu = false;
                            spinWheel.reset();
                        }
                        //THEM1
                        else if (menuButtons[mainMenuIndex] == &instructionBtn) {
                            showInstruction = true;
                            instructionPage = 0;
                            instructionSprite.setTexture(instructionTextures[0]);
                        }
                        //THEM3
                        else if (menuButtons[mainMenuIndex] == &loadBtn) {
                            if (!isLoggedIn) {
                                showLoadErrorPopup = true;
                            }
                            else {
                                showLoadPopup = true;
                                loadIndex = 0;
                            }
                        }


                    }
                }
                // THEM
                else if (event.type == sf::Event::KeyPressed && showMapMenu) {
                    if (event.key.code == sf::Keyboard::Left && mapIndex > 0)
                        mapIndex--;
                    else if (event.key.code == sf::Keyboard::Right && mapIndex < 3) // 4 map -> index 0..3
                        mapIndex++;
                    else if (event.key.code == sf::Keyboard::Enter) {
                        if (unlockedMaps[mapIndex]) {
                            if (mapIndex == 0) selectedMap = "Farm";
                            else if (mapIndex == 1) selectedMap = "Space";
                            else if (mapIndex == 2) selectedMap = "Beach";
                            else if (mapIndex == 3) selectedMap = "Dungeon";

                            showMapMenu = false;
                            readyToStartGame = true;  // đánh dấu người chơi thật sự đã chọn
                        }
                    }
                    else if (event.key.code == sf::Keyboard::Escape) {
                        showMapMenu = false;
                        showMainMenu = true;
                        mainMenuIndex = 0;
                    }
                }
            

            }
        }

        if (showSpin) {
            spinWheel.update();
            if (!spinWheel.isSpinningNow() && spinWheel.hasReward() && !showRewardPopup) {
                showRewardPopup = true;
            }
        }
        //-------------VONG LAP GAME------------------
        if (readyToStartGame && !selectedMap.empty()) {
            backgroundMusic.stop();
            gameManager.loadUnlockState();
            gameManager.startGame(selectedMap);
            gameManager.run();

            if (gameManager.isVictoryState()) {
                int currentIndex = mapIndex;
                if (currentIndex + 1 < unlockedMaps.size()) {
                    unlockedMaps[currentIndex + 1] = true;
                    gameManager.saveUnlockState();
                }
            }

            // Nếu muốn quay lại menu chính
            if (gameManager.shouldReturnToMenu()) {
                gameManager.setReturnToMenu();
                showMainMenu = true;
                readyToStartGame = false;
                selectedMap.clear();
                if (volumeLevel > 0) {
                    int index = volumeLevel / 2;
                    backgroundMusic.setVolume(volumeMap[index]);  // Đặt lại volume để đảm bảo
                    backgroundMusic.play();
                }
                continue;
            }

            selectedMap.clear();
            readyToStartGame = false;
            showMainMenu = true;
        }

        window.clear();
        window.draw(backgroundSprite);
        //////////////////////////////
        if (showMapMenu) {
            if (mapIndex == 0) {
                window.draw(frameSprite1);
                window.draw(right2BtnSprite);
            }
            else if (mapIndex == 1) {
                window.draw(frameSprite2);
                window.draw(right2BtnSprite);
                window.draw(left2BtnSprite);
            }
            else if (mapIndex == 2) {
                window.draw(frameSprite3);
                window.draw(right2BtnSprite);
                window.draw(left2BtnSprite);
            }
            else {
                window.draw(frameSprite4);
                window.draw(right2BtnSprite);
                window.draw(left2BtnSprite);
            }
            if (!unlockedMaps[0] && mapIndex == 0)
                window.draw(lockMapSprite);
            else if (!unlockedMaps[1] && mapIndex == 1)
                window.draw(lockMapSprite);
            else if (!unlockedMaps[2] && mapIndex == 2)
                window.draw(lockMapSprite);
            else if (!unlockedMaps[3] && mapIndex == 3)
                window.draw(lockMapSprite);
        }



        if (showMainMenu) {
            if (mainMenuIndex >= menuButtons.size()) {
                mainMenuIndex = 0; // hoặc menuButtons.size() - 1
            }

            for (size_t i = 0; i < menuButtons.size(); ++i) {
                menuButtons[i]->setColor(i == mainMenuIndex ? sf::Color::Yellow : sf::Color::White);
                menuButtons[i]->draw(window);
            }
            if (!isLoggedIn) {
                loginBtn.draw(window);
                signupBtn.draw(window);
            }
            else {
                logoutBtn.draw(window);
            }
        }

        if (showSignupPopup) {
            window.draw(signupPopupSprite);

            sf::RectangleShape selector(sf::Vector2f(400, 40));
            selector.setFillColor(sf::Color::Transparent);
            selector.setOutlineColor(sf::Color::Yellow);
            selector.setOutlineThickness(2);

            if (signupFieldIndex == 0) {
                selector.setSize(sf::Vector2f(400, 40));
                selector.setPosition(520, 260);
            }
            else if (signupFieldIndex == 1) {
                selector.setSize(sf::Vector2f(400, 40));
                selector.setPosition(520, 310);
            }
            else {
                selector.setSize(sf::Vector2f(272, 40));
                selector.setPosition(648, 360);
            }

            window.draw(selector);

            window.draw(signupUsernameText);
            window.draw(signupPasswordText);
            window.draw(confirmPasswordText);
        }


        if (showLoginPopup) {
            window.draw(loginPopupSprite);

            sf::RectangleShape selector(sf::Vector2f(400, 40));
            selector.setFillColor(sf::Color::Transparent);
            selector.setOutlineColor(sf::Color::Yellow);
            selector.setOutlineThickness(2);
            selector.setPosition(isTypingUsername ? sf::Vector2f(520, 260) : sf::Vector2f(520, 310));
            window.draw(selector);

            window.draw(usernameText);
            window.draw(passwordText);
        }

        if (showQuitConfirm) {
            window.draw(confirmSprite);
            window.draw(cancelBtnSprite);
            window.draw(quitBtnSprite);

            sf::FloatRect bounds = (quitConfirmIndex == 0) ? cancelBtnSprite.getGlobalBounds() : quitBtnSprite.getGlobalBounds();
            sf::RectangleShape selector(sf::Vector2f(bounds.width, bounds.height));
            selector.setFillColor(sf::Color::Transparent);
            selector.setOutlineColor(sf::Color::Yellow);
            selector.setOutlineThickness(4);
            selector.setPosition(bounds.left, bounds.top);
            window.draw(selector);
        }

        else if (showLogoutConfirm) {
            window.draw(logoutConfirmSprite);
            window.draw(cancelBtnSprite);
            window.draw(logoutPopupSprite);

            sf::FloatRect bounds = (logoutConfirmIndex == 0) ? cancelBtnSprite.getGlobalBounds() : quitBtnSprite.getGlobalBounds();
            sf::RectangleShape selector(sf::Vector2f(bounds.width, bounds.height));
            selector.setFillColor(sf::Color::Transparent);
            selector.setOutlineColor(sf::Color::Yellow);
            selector.setOutlineThickness(4);
            selector.setPosition(bounds.left, bounds.top);
            window.draw(selector);
        }

        else if (showSettingsMenu) {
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

        if (showSpin) {
            int tokens = gameManager.getSpinTokens();
            bool canSpin = (tokens > 0);
            spinWheel.draw(gameManager, window, font, tokens, canSpin);
        }

        if (showBackpackPopup) {
            int mapIndex = backpackPage;
            window.draw(backpackSprite);
            unlockedType1.setPosition(440, 470);
            window.draw(unlockedType1);
            unlockedType2.setPosition(725, 470);
            window.draw(unlockedType2);
            if (!gameManager.unlockedTowersForMaps[mapIndex][1]) {
                // Toạ độ lock overlay trên tower 2 (giả sử nằm bên phải)
                locked.setPosition(725, 470);
                window.draw(locked);
            }
        }

        if (showSignupErrorPopup) {
            window.draw(signupErrorSprite);
            sf::RectangleShape selector(sf::Vector2f(400, 40));
            selector.setFillColor(sf::Color::Transparent);
            selector.setOutlineColor(sf::Color::Yellow);
            selector.setOutlineThickness(2);

            if (signupFieldIndex == 0) {
                selector.setSize(sf::Vector2f(400, 40));
                selector.setPosition(520, 260);
            }
            else if (signupFieldIndex == 1) {
                selector.setSize(sf::Vector2f(400, 40));
                selector.setPosition(520, 310);
            }
            else {
                selector.setSize(sf::Vector2f(272, 40));
                selector.setPosition(648, 360);
            }

            window.draw(selector);

            window.draw(signupUsernameText);
            window.draw(signupPasswordText);
            window.draw(confirmPasswordText);
        }
        if (showLoginErrorPopup) {
            window.draw(loginErrorSprite);
            sf::RectangleShape selector(sf::Vector2f(400, 40));
            selector.setFillColor(sf::Color::Transparent);
            selector.setOutlineColor(sf::Color::Yellow);
            selector.setOutlineThickness(2);
            selector.setPosition(isTypingUsername ? sf::Vector2f(520, 260) : sf::Vector2f(520, 310));
            window.draw(selector);


            window.draw(usernameText);
            window.draw(passwordText);
        }

        //THEM3
        if (showLoadPopup) {
            window.draw(loadPopupSprite); 
            drawLoadPopup(window, loadSlotIndex);
        }

        if (showLoadErrorPopup) {
            window.draw(loadErrorSprite);
            sf::Texture resumeTexture;
            resumeTexture.loadFromFile("img/menu/resume/resume_button.png");
            sf::Sprite resumeSprite(resumeTexture);
            resumeSprite.setScale(1.4f, 1.3f);
            resumeSprite.setPosition(505, 420); 
            // Highlight
            if (loadErrorIndex == 0) {
                sf::FloatRect bounds = resumeSprite.getGlobalBounds();
                sf::RectangleShape selector(sf::Vector2f(bounds.width, bounds.height));
                selector.setFillColor(sf::Color::Transparent);
                selector.setOutlineColor(sf::Color::Yellow);
                selector.setOutlineThickness(4);
                selector.setPosition(bounds.left, bounds.top);
                window.draw(selector);
            }

            window.draw(resumeSprite);
        }

        window.display();
    }
    return 0;
}
