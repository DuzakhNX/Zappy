/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** exemple.cpp
*/

#include "input.hpp"

Contenter contenter;
Vector2i heroAnim(0, Down);


void checkBtn()
{
    if (!contenter.needResetAnim) {

        if (contenter.input.getButton().left == true) {
            heroAnim.y = Left;
            contenter.heroSprite.move(-WALK_SPEED, 0);
            contenter.heroIdle = false;

        } else if (contenter.input.getButton().right == true) {
            heroAnim.y = Right;
            contenter.heroSprite.move(WALK_SPEED, 0);
            contenter.heroIdle = false;

        } else if (contenter.input.getButton().up == true) {
            heroAnim.y = Up;
            contenter.heroSprite.move(0, -WALK_SPEED);
            contenter.heroIdle = false;

        } else if (contenter.input.getButton().down == true) {
            heroAnim.y = Down;
            contenter.heroSprite.move(0, WALK_SPEED);
            contenter.heroIdle = false;

        } else {
            contenter.heroIdle = true;
        }

        if (contenter.input.getButton().attack == true) {
            contenter.needResetAnim = true;
            heroAnim.x = 0;
            heroAnim.y += 4;
        }
    }
    
    if (contenter.input.getButton().escape == true) {
        contenter.window.close();
    }
}

void animPlayer()
{
    contenter.heroSprite.setTextureRect(IntRect(heroAnim.x * SPRITE_SIZE, heroAnim.y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE));
    if (contenter.heroAnimClock.getElapsedTime().asSeconds() > 0.1f) {

        if (static_cast<unsigned int>(heroAnim.x * SPRITE_SIZE) >= contenter.heroTexture.getSize().x - SPRITE_SIZE) {
            heroAnim.x = 0;
            if (contenter.needResetAnim) {
                contenter.needResetAnim = false;
                heroAnim.y -= 4;
            }

        } else {
            if (!contenter.heroIdle || contenter.needResetAnim) {
                heroAnim.x++;
            }
        }
        contenter.heroAnimClock.restart();
    }
}

// void renderWorld(sf::RenderWindow& window, const std::vector<std::vector<std::string>>& map,
//     int mapWidth, int mapHeight) {
//     int rows = map.size();
//     int cols = map[0].size();

//     float tileWidth = static_cast<float>(mapWidth) / cols;
//     float tileHeight = static_cast<float>(mapHeight) / rows;

//     float offsetX = (WIN_WIDTH - mapWidth) / 2;
//     float offsetY = (WIN_HEIGHT - mapHeight) / 2;

//     for (int i = 0; i < cols; ++i) {
//         for (int j = 0; j < rows; ++j) {
//             sf::RectangleShape tile(sf::Vector2f(tileWidth, tileHeight));
//             tile.setPosition(offsetX + i * tileWidth, offsetY + j * tileHeight);
//             tile.setFillColor(sf::Color::Green);
//             tile.setOutlineThickness(1);
//             tile.setOutlineColor(sf::Color::Black);
//             window.draw(tile);

//             if (!map[j][i].empty()) {
//                 sf::Text text;
//                 sf::Font font;
//                 if (!font.loadFromFile("font/font.ttf")) {
//                     std::cout << "Erreur chargement police" << std::endl;
//                 }
//                 text.setFont(font);
//                 text.setString(map[j][i]);
//                 text.setCharacterSize(12);
//                 text.setFillColor(sf::Color::White);
//                 text.setPosition(offsetX + i * tileWidth, offsetY + j * tileHeight);
//                 window.draw(text);
//             }
//         }
//     }
// }

// void draw_map(sf::RenderWindow& window)
// {
//     window.clear(Color::Black);
//     window.setVerticalSyncEnabled(true);
//     if (!contenter.heroTexture.loadFromFile("images/hero_sheet_blue.png"))
//         cout << "Erreur chargement texture hero" << endl;
    
//     contenter.heroSprite.setTexture(contenter.heroTexture);
//     int rows = 8;
//     int cols = 8;
//     int mapWidth = WIN_WIDTH;
//     int mapHeight = WIN_HEIGHT;
//     std::vector<std::vector<std::string>> map(rows, std::vector<std::string>(cols, ""));
//     //contenter.heroSprite.setTextureRect(IntRect(heroAnim.x * SPRITE_SIZE, heroAnim.y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE));

//     while (window.isOpen()) {
//         Event event;
//         while (window.pollEvent(event)) {

//            contenter.input.inputHandler(event, window);
//         }
//         checkBtn();
//         animPlayer();

//         window.clear(Color::Black);
//         renderWorld(window, map, mapWidth, mapHeight);
//         window.draw(contenter.heroSprite);
//         window.display();
//     }
// }

void draw_map(sf::RenderWindow *window, mapdata_t *mapData) {
    
    const int tileSize = 50;
    float offsetX = WIN_WIDTH / 2 - (mapData->width * tileSize) / 8;
    float offsetY = WIN_HEIGHT / 2 - (mapData->height * tileSize) / 8;

    for (int y = 0; y < mapData->height; ++y) {
        for (int x = 0; x < mapData->width; ++x) {
            sf::ConvexShape tile;
            tile.setPointCount(4);
            tile.setPoint(0, sf::Vector2f((x - y) * tileSize / 2 + offsetX, (x + y) * tileSize / 4 + offsetY));
            tile.setPoint(1, sf::Vector2f((x - y + 1) * tileSize / 2 + offsetX, (x + y) * tileSize / 4 + offsetY));
            tile.setPoint(2, sf::Vector2f((x - y + 1) * tileSize / 2 + offsetX, (x + y + 1) * tileSize / 4 + offsetY));
            tile.setPoint(3, sf::Vector2f((x - y) * tileSize / 2 + offsetX, (x + y + 1) * tileSize / 4 + offsetY));

            if ((x + y) % 2 == 0) {
                tile.setFillColor(sf::Color(200, 200, 200));
            } else {
                tile.setFillColor(sf::Color(150, 150, 150));
            }

            tile.setOutlineThickness(1);
            tile.setOutlineColor(sf::Color::Black);
            window->draw(tile);
        }
    }
}


int main(int argc, char* argv[])
{
    mapdata_t mapData;
    if (argc != 5) {
        std::cerr << "Usage: " << argv[0] << " -p <port> -h <host>" << std::endl;
        return 84;
    }

    unsigned short port = 0;
    std::string host;

    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "-p" && i + 1 < argc) {
            port = static_cast<unsigned short>(std::stoi(argv[i + 1]));
            ++i;
        } else if (std::string(argv[i]) == "-h" && i + 1 < argc) {
            host = argv[i + 1];
            ++i;
        }
    }

    if (port == 0 || host.empty()) {
        std::cerr << "Invalid port or host" << std::endl;
        return 84;
    }

    return gui_server(host, port, &mapData);
}