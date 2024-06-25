/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** exemple.cpp
*/

#include "input.hpp"
#include "tiles.hpp"

Contenter contenter;
//Vector2i heroAnim(0, Down);


// void checkBtn()
// {
//     if (!contenter.needResetAnim) {

//         if (contenter.input.getButton().left == true) {
//             heroAnim.y = Left;
//             contenter.heroSprite.move(-WALK_SPEED, 0);
//             contenter.heroIdle = false;

//         } else if (contenter.input.getButton().right == true) {
//             heroAnim.y = Right;
//             contenter.heroSprite.move(WALK_SPEED, 0);
//             contenter.heroIdle = false;

//         } else if (contenter.input.getButton().up == true) {
//             heroAnim.y = Up;
//             contenter.heroSprite.move(0, -WALK_SPEED);
//             contenter.heroIdle = false;

//         } else if (contenter.input.getButton().down == true) {
//             heroAnim.y = Down;
//             contenter.heroSprite.move(0, WALK_SPEED);
//             contenter.heroIdle = false;

//         } else {
//             contenter.heroIdle = true;
//         }

//         if (contenter.input.getButton().attack == true) {
//             contenter.needResetAnim = true;
//             heroAnim.x = 0;
//             heroAnim.y += 4;
//         }
//     }
    
//     if (contenter.input.getButton().escape == true) {
//         contenter.window.close();
//     }
// }

// void animPlayer()
// {
//     contenter.heroSprite.setTextureRect(IntRect(heroAnim.x * SPRITE_SIZE, heroAnim.y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE));
//     if (contenter.heroAnimClock.getElapsedTime().asSeconds() > 0.1f) {

//         if (static_cast<unsigned int>(heroAnim.x * SPRITE_SIZE) >= contenter.heroTexture.getSize().x - SPRITE_SIZE) {
//             heroAnim.x = 0;
//             if (contenter.needResetAnim) {
//                 contenter.needResetAnim = false;
//                 heroAnim.y -= 4;
//             }

//         } else {
//             if (!contenter.heroIdle || contenter.needResetAnim) {
//                 heroAnim.x++;
//             }
//         }
//         contenter.heroAnimClock.restart();
//     }
// }
/*
struct Contenter {
        Font font;
        Text txt;
        RenderWindow window;
        Input input;
        int posX = 1;
        char temp[256];
        Texture heroTexture;
        Sprite heroSprite;
        Clock heroAnimClock;
        bool heroIdle = true;
        bool needResetAnim = false;
};
*/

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

void fillScreenWithSprite(sf::RenderWindow *window) {

    sf::Texture spriteTexture;
    if (!spriteTexture.loadFromFile("images/Water.jpg")) {
        std::cerr << "Failed to load sprite texture" << std::endl;
        return;
    }
    sf::Sprite sprite(spriteTexture);
    sf::Vector2u textureSize = sprite.getTexture()->getSize();
    int spriteWidth = textureSize.x;
    int spriteHeight = textureSize.y;

    for (int y = 0; y < WIN_HEIGHT; y += spriteHeight) {
        for (int x = 0; x < WIN_WIDTH; x += spriteWidth) {
            sprite.setPosition(static_cast<float>(x), static_cast<float>(y));
            window->draw(sprite);
        }
    }
}

void displayResources(sf::RenderWindow *window, const Resources& resources) {
    sf::Font font;
    if (!font.loadFromFile("font/arial.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
        return;
    }

    sf::Text text;
    text.setFont(font);
    text.setCharacterSize(14);
    text.setFillColor(sf::Color::Black);

    std::stringstream ss;
    ss << "Food: " << resources.food << "\n"
       << "Linemate: " << resources.linemate << "\n"
       << "Deraumere: " << resources.deraumere << "\n"
       << "Sibur: " << resources.sibur << "\n"
       << "Mendiane: " << resources.mendiane << "\n"
       << "Phiras: " << resources.phiras << "\n"
       << "Thystame: " << resources.thystame << "\n";

    text.setString(ss.str());
    text.setPosition(300, 50);

    window->draw(text);
}

void parse_ppo_message(const std::string& message, std::vector<PlayerData>& players) {
    // std::istringstream stream(message);
    // std::string command;
    // int id, x, y, orientation;

    // stream >> command >> id >> x >> y >> orientation;

    // if (command == "ppo") {
    //     for (auto& player : players) {
    //         if (player.id == id) {
    //             player.x = x;
    //             player.y = y;
    //             player.orientation = orientation;
    //             player.sprite.setPosition(player.x * 50, player.y * 50);  // Adjust position as needed
    //             break;
    //         }
    //     }
    // }
    
    std::istringstream stream(message);
    std::string command;
    int id, x, y, orientation;
    stream >> command >> id >> x >> y >> orientation;
    auto it = std::find_if(players.begin(), players.end(), [id](const PlayerData& player) { return player.id == id; });
    if (it != players.end()) {
        it->x = x;
        it->y = y;
        update_player_orientation(*it, orientation, x, y);
        it->sprite.setPosition(x * SPRITE_SIZE, y * SPRITE_SIZE);  // Update position
    }
}

void parse_plv_message(const std::string& message, std::vector<PlayerData>& players) {
    std::istringstream stream(message);
    std::string command;
    int id, level;

    stream >> command >> id >> level;

    if (command == "plv") {
        for (auto& player : players) {
            if (player.id == id) {
                player.level = level;
                break;
            }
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