/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** exemple.cpp
*/


//#include "header.hpp"
#include "input.hpp"
Contenter contenter;
Vector2i heroAnim(0, Down);

struct Resource {
    std::string name;
    float density;
};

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

std::vector<Resource> resources = {
    {"food", 0.5},
    {"linemate", 0.3},
    {"deraumere", 0.15},
    {"sibur", 0.1},
    {"mendiane", 0.1},
    {"phiras", 0.08},
    {"thystame", 0.05}
};

void populateResources(std::vector<std::vector<std::string>>& map, int rows, int cols) {
    std::mt19937 gen(static_cast<unsigned int>(std::time(0)));
    std::uniform_int_distribution<int> distRows(0, rows - 1);
    std::uniform_int_distribution<int> distCols(0, cols - 1);

    for (const auto& resource : resources) {
        int totalResources = static_cast<int>(rows * cols * resource.density);
        for (int i = 0; i < totalResources; ++i) {
            int r = distRows(gen);
            int c = distCols(gen);
            map[r][c] = resource.name;
        }
    }
}

void renderWorld(sf::RenderWindow& window, const std::vector<std::vector<std::string>>& map) {
    int rows = map.size();
    int cols = map[0].size();

    float tileWidth = static_cast<float>(WIN_WIDTH) / cols;
    float tileHeight = static_cast<float>(WIN_HEIGHT) / rows;

    for (int i = 0; i < cols; ++i) {
        for (int j = 0; j < rows; ++j) {
            sf::RectangleShape tile(sf::Vector2f(tileWidth, tileHeight));
            tile.setPosition(i * tileWidth, j * tileHeight);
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
                text.setPosition(i * tileWidth, j * tileHeight);
                window.draw(text);
            }
        }
    }
}

int main()
{
    contenter.window.create(VideoMode(WIN_WIDTH, WIN_HEIGHT), "Joel's C++ game graphics");
    contenter.window.setVerticalSyncEnabled(true);
    if (!contenter.heroTexture.loadFromFile("images/hero_sheet_blue.png"))
        cout << "Erreur chargement texture hero" << endl;
    
    contenter.heroSprite.setTexture(contenter.heroTexture);
    int rows = 8;
    int cols = 8;
    std::vector<std::vector<std::string>> map(rows, std::vector<std::string>(cols, ""));
    populateResources(map, rows, cols);

    //contenter.heroSprite.setTextureRect(IntRect(heroAnim.x * SPRITE_SIZE, heroAnim.y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE));

    while (contenter.window.isOpen()) {
        Event event;
        while (contenter.window.pollEvent(event)) {

           contenter.input.inputHandler(event, contenter.window);
        }
        checkBtn();
        animPlayer();

        contenter.window.clear(Color::Black);
        renderWorld(contenter.window, map);
        contenter.window.draw(contenter.heroSprite);
        contenter.window.display();
    }
    return 0;
}