#include "Inventory.h"

Inventory::Inventory() : coins(100), tokens(0) {
    // Tower type 0 luôn có sẵn
    ownedTowerTypes.push_back(0);
}

int Inventory::getCoins() const { return coins; }
int Inventory::getTokens() const { return tokens; }
const std::vector<int>& Inventory::getOwnedTowerTypes() const { return ownedTowerTypes; }

void Inventory::setCoins(int a) {
    coins = a;
}

void Inventory::setTokens(int a) {
    tokens = a;
}

void Inventory::addCoins(int amount) { coins += amount; }
bool Inventory::spendCoins(int amount) {
    if (coins >= amount) {
        coins -= amount;
        return true;
    }
    return false;
}

void Inventory::addTokens(int amount) { tokens += amount; }
bool Inventory::spendToken() {
    if (tokens > 0) {
        tokens--;
        return true;
    }
    return false;
}

void Inventory::addTower(int towerType) {
    if (!hasTower(towerType)) {
        ownedTowerTypes.push_back(towerType);
    }
}

bool Inventory::hasTower(int towerType) const {
    return std::find(ownedTowerTypes.begin(), ownedTowerTypes.end(), towerType) != ownedTowerTypes.end();
}

void Inventory::rewardVictory() {
    addTokens(1);
    addCoins(250);
}
