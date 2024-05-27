/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** exemple.cpp
*/


//#include "header.hpp"
#include "input.hpp"
Contenter contenter;

Map gameMap = {10, 10, {{0, 1, 0, 0, 1, 0, 0, 1, 0, 0},
                        {1, 0, 1, 0, 0, 1, 0, 1, 0, 0},
                        {0, 1, 0, 1, 0, 0, 1, 0, 1, 0},
                        {1, 0, 1, 0, 0, 1, 0, 1, 0, 0},
                        {0, 1, 0, 1, 0, 0, 1, 0, 1, 0},
                        {1, 0, 1, 0, 0, 1, 0, 1, 0, 0},
                        {0, 1, 0, 1, 0, 0, 1, 0, 1, 0},
                        {1, 0, 1, 0, 0, 1, 0, 1, 0, 0},
                        {0, 1, 0, 1, 0, 0, 1, 0, 1, 0},
                        {1, 0, 1, 0, 0, 1, 0, 1, 0, 0}}};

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

sf::Color getTileColor(int state) {
    switch (state) {
        case 0: return sf::Color::Green;  // Example: Empty tile
        case 1: return sf::Color::Blue;   // Example: Tile with a player
        case 2: return sf::Color::Red;    // Example: Tile with a resource
        default: return sf::Color::White; // Default color
    }
}

// void renderWorld(sf::RenderWindow& window) {
//     sf::RectangleShape tile(sf::Vector2f(80, 80));
//     for (int x = 0; x < gameMap.map_width; ++x) {
//         for (int y = 0; y < gameMap.map_height; ++y) {
//             tile.setPosition(x * 80, y * 80);
//             // Ensure we are within bounds
//             if (x < gameMap.tileStates.size() && y < gameMap.tileStates[x].size()) {
//                 int state = gameMap.tileStates[y][x]; // Get the state of the current tile
//                 tile.setFillColor(getTileColor(state)); // Set the color based on the state
//             } else {
//                 // Debugging output in case of out-of-bounds access
//                 std::cerr << "Out of bounds access at (" << x << ", " << y << ")" << std::endl;
//                 tile.setFillColor(sf::Color::Magenta); // Color for out-of-bounds, for visual debugging
//             }
//             window.draw(tile);
//         }
//     }
// }

void renderWorld(sf::RenderWindow& window)
{
    int rows = 8;
    int cols = 8;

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
    //contenter.heroSprite.setTextureRect(IntRect(heroAnim.x * SPRITE_SIZE, heroAnim.y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE));

    while (contenter.window.isOpen()) {
        Event event;
        while (contenter.window.pollEvent(event)) {

           contenter.input.inputHandler(event, contenter.window);
        }
        checkBtn();
        animPlayer();

        contenter.window.clear(Color::Black);
        renderWorld(contenter.window);
        contenter.window.draw(contenter.heroSprite);
        contenter.window.display();
    }
    return 0;
}

// int main() {
//     sf::RenderWindow window(sf::VideoMode(800, 600), "Zappy GUI");

//     while (window.isOpen()) {
//         sf::Event event;
//         while (window.pollEvent(event)) {
//             if (event.type == sf::Event::Closed)
//                 window.close();
//         }
        
//         window.clear();
//         renderWorld(window);
//         window.display();
//     }
//     return 0;
// }
