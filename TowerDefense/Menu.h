#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class MapMenu {
private:
    std::vector<std::string> maps;
    std::vector<sf::Text> textOptions;
    int selectedIndex = 0;
    sf::Font font;

public:
    MapMenu(const std::vector<std::string>& mapList, const sf::Font& fnt);
    void draw(sf::RenderWindow& window);
    void moveUp();
    void moveDown();
    std::string getSelectedMap() const;
};
