#include "Menu.h"

MapMenu::MapMenu(const std::vector<std::string>& mapList, const sf::Font& fnt)
    : maps(mapList), font(fnt) {
    for (size_t i = 0; i < maps.size(); ++i) {
        sf::Text text(maps[i], font, 36);
        text.setPosition(100.f, 100.f + i * 50.f);
        textOptions.push_back(text);
    }
}

void MapMenu::draw(sf::RenderWindow& window) {
    for (size_t i = 0; i < textOptions.size(); ++i) {
        textOptions[i].setFillColor(i == selectedIndex ? sf::Color::Yellow : sf::Color::White);
        window.draw(textOptions[i]);
    }
}

void MapMenu::moveUp() {
    if (selectedIndex > 0) selectedIndex--;
}

void MapMenu::moveDown() {
    if (selectedIndex + 1 < maps.size()) selectedIndex++;
}

std::string MapMenu::getSelectedMap() const {
    if (maps[selectedIndex] == "Farm")
        return "map1.txt";
    else if (maps[selectedIndex] == "Space")
        return "map2.txt";
    else
        return ""; // fallback tránh lỗi
}
