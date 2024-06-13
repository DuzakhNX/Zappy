#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>

const int WIN_WIDTH = 1248;
const int WIN_HEIGHT = 1024;

void renderWorld(sf::RenderWindow& window, const std::vector<std::vector<std::string>>& map, int mapWidth, int mapHeight) {
    int rows = map.size();
    int cols = map[0].size();

    float tileWidth = static_cast<float>(mapWidth) / cols;
    float tileHeight = static_cast<float>(mapHeight) / rows;

    // Calculate the offsets to center the map
    float offsetX = (WIN_WIDTH - mapWidth) / 2;
    float offsetY = (WIN_HEIGHT - mapHeight) / 2;

    for (int i = 0; i < cols; ++i) {
        for (int j = 0; j < rows; ++j) {
            sf::RectangleShape tile(sf::Vector2f(tileWidth, tileHeight));
            tile.setPosition(offsetX + i * tileWidth, offsetY + j * tileHeight);
            tile.setFillColor(sf::Color::White);
            tile.setOutlineThickness(1);
            tile.setOutlineColor(sf::Color::Black);
            window.draw(tile);

            if (!map[j][i].empty()) {
                sf::Text text;
                sf::Font font;
                if (!font.loadFromFile("font/font.ttf")) {
                    std::cout << "Erreur chargement police" << std::endl;
                }
                text.setFont(font);
                text.setString(map[j][i]);
                text.setCharacterSize(12);
                text.setFillColor(sf::Color::Black);
                text.setPosition(offsetX + i * tileWidth, offsetY + j * tileHeight);
                window.draw(text);
            }
        }
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "Centered Map");

    std::vector<std::vector<std::string>> map = {
        {"A", "B", "C"},
        {"D", "E", "F"},
        {"G", "H", "I"}
    };

    int mapWidth = 30;
    int mapHeight = 30;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear();
        renderWorld(window, map, mapWidth, mapHeight);
        window.display();
    }

    return 0;
}
