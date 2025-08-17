#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

class Inventory {
private:
    int coins;
    int tokens;
    std::vector<int> ownedTowerTypes; // Lưu type các tower đã sở hữu (0,1,2...)

public:
    Inventory();

    // Getter
    int getCoins() const;
    int getTokens() const;
    void setCoins(int);
    void setTokens(int);
    const std::vector<int>& getOwnedTowerTypes() const;

    // Setter / Modifier
    void addCoins(int amount);
    bool spendCoins(int amount);
    void addTokens(int amount);
    bool spendToken();

    // Tower management
    void addTower(int towerType);
    bool hasTower(int towerType) const;

    // Reward
    void rewardVictory();
};
