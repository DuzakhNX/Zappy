#include "header.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <cstring>
#include "tiles.hpp"

enum Orientation {
    Up = 0,
    Right = 1,
    Down = 2,
    Left = 3
};

bool start_ppo = false;

std::unordered_map<std::string, sf::Texture> loadResourceTextures() {
    std::unordered_map<std::string, sf::Texture> textures;

    const std::vector<std::pair<std::string, std::string>> resourceFiles = {
        {"food", "images/food1.png"},
        {"linemate", "images/linemate.png"},
        {"deraumere", "images/deraumere.png"},
        {"sibur", "images/sibur.png"},
        {"mendiane", "images/mendiane.png"},
        {"phiras", "images/phiras.png"},
        {"thystame", "images/thystame.png"},
        {"player", "images/hero_sheet1.png"}
    };

    for (const auto& resource : resourceFiles) {
        sf::Texture texture;
        if (texture.loadFromFile(resource.second)) {
            textures[resource.first] = texture;
        } else {
            std::cerr << "Failed to load texture for " << resource.first << std::endl;
        }
    }

    return textures;
}

void update_player_orientation(PlayerData& player, int newOrientation, int x, int y) {
    player.orientation = newOrientation;
    player.x = x;
    player.y = y;
    player.sprite.setPosition(static_cast<float>(x * SPRITE_SIZE), static_cast<float>(y * SPRITE_SIZE)); // Update position

    switch (newOrientation) {
        case 1: player.sprite.setTextureRect(sf::IntRect(0, Down * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
        case 2: player.sprite.setTextureRect(sf::IntRect(0, Right * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
        case 3: player.sprite.setTextureRect(sf::IntRect(0, Up * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
        case 4: player.sprite.setTextureRect(sf::IntRect(0, Left * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
    }
}


void log_tile_resources(int x, int y, const Resources& resources) {
    std::cout << "Tile (" << x << ", " << y << ") Resources:\n"
              << "  Food: " << resources.food << "\n"
              << "  Linemate: " << resources.linemate << "\n"
              << "  Deraumere: " << resources.deraumere << "\n"
              << "  Sibur: " << resources.sibur << "\n"
              << "  Mendiane: " << resources.mendiane << "\n"
              << "  Phiras: " << resources.phiras << "\n"
              << "  Thystame: " << resources.thystame << "\n";
}

void parse_bct_message(const std::string& message, mapdata_t* mapData) {
    std::istringstream stream(message);
    std::string command;
    int x, y;
    Resources resources;
    std::cout << "Received message in parse_bct_message: " << message << std::endl;

    stream >> command >> x >> y >> resources.food >> resources.linemate >> resources.deraumere
        >> resources.sibur >> resources.mendiane >> resources.phiras >> resources.thystame;

    if (command == "bct" && x >= 0 && x < mapData->width && y >= 0 && y < mapData->height) {
        mapData->tiles[y][x].resources = resources;
        log_tile_resources(x, y, resources);
    }
}

void parse_pnw_message(const std::string& message, std::vector<PlayerData>& players, const std::unordered_map<std::string, sf::Texture>& textures) {
    std::istringstream stream(message);
    std::string command;
    int id, x, y, orientation, level;
    std::string teamName;

    stream >> command >> id >> x >> y >> orientation >> level >> teamName;

    if (command == "pnw") {
        PlayerData newPlayer;
        newPlayer.id = id;
        newPlayer.x = x;
        newPlayer.y = y;
        newPlayer.orientation = orientation;
        newPlayer.level = level;
        newPlayer.teamName = teamName;
        newPlayer.sprite.setTexture(textures.at("player"));
        std::cout << newPlayer.x <<  newPlayer.y << std::endl;

        switch (orientation) {
            case 1: newPlayer.sprite.setTextureRect(sf::IntRect(0, Down * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
            case 2: newPlayer.sprite.setTextureRect(sf::IntRect(0, Right * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
            case 3: newPlayer.sprite.setTextureRect(sf::IntRect(0, Up * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
            case 4: newPlayer.sprite.setTextureRect(sf::IntRect(0, Left * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE)); break;
        }
        //newPlayer.sprite.setPosition(x * SPRITE_SIZE, y * SPRITE_SIZE);
        players.push_back(newPlayer);
        start_ppo = true;
    }
}

void parse_pbc_message(const std::string& message) {
    std::cout << "Broadcast message: " << message << std::endl;
}

void parse_pic_message(const std::string& message) {
    std::cout << "Incantation started: " << message << std::endl;
}

void handle_server_messages(const std::vector<std::string>& messages, mapdata_t* mapData,
    const std::unordered_map<std::string, sf::Texture>& textures,
    TeamData* teamData, std::vector<PlayerData>& players) {
    for (const std::string& message : messages) {
        if (message.substr(0, 3) == "bct") {
            parse_bct_message(message, mapData);
        } else if (message.substr(0, 3) == "tna") {
            parse_tna_message(message, teamData);
        } else if (message.substr(0, 3) == "ppo") {
            parse_ppo_message(message, players);
        } else if (message.substr(0, 3) == "plv") {
            parse_plv_message(message, players);
        } else if (message.substr(0, 3) == "pnw") {
            parse_pnw_message(message, players, textures);
        } else if (message.substr(0, 3) == "pin") {
            parse_pin_message(message, players);
        }
    }
}

void draw_map(sf::RenderWindow* window, mapdata_t* mapData,
    const std::unordered_map<std::string, sf::Texture>& textures, const std::vector<PlayerData>& players) {
    const int tileSize = 20; // Size of the tile
    const int spacing = 500; // Spacing between tiles
    sf::Texture tileTexture;
    sf::Font font;
    sf::Text playerInfoText;

    if (!font.loadFromFile("font/arial.ttf")) {
        std::cerr << "Failed to load font" << std::endl;
        return;
    }

    playerInfoText.setFont(font);
    playerInfoText.setCharacterSize(20);
    playerInfoText.setFillColor(sf::Color::Black);
    playerInfoText.setString("Test Text");
    playerInfoText.setPosition(10, 10);

    if (!tileTexture.loadFromFile("images/tiles4.png")) {
        std::cerr << "Failed to load tile texture" << std::endl;
        return;
    }

    float offsetX = WIN_WIDTH / 2 - (mapData->width * (tileSize + spacing)) / 4;
    float offsetY = WIN_HEIGHT / 2 - (mapData->height * (tileSize + spacing)) / 4;

    for (int y = 0; y < mapData->height; ++y) {
        for (int x = 0; x < mapData->width; ++x) {
            Tile tile(tileTexture,
                (x - y) * (tileSize + spacing) / 2 + offsetX,
                (x + y) * (tileSize + spacing) / 4 + offsetY);
            tile.setResources(mapData->tiles[y][x].resources, textures);

            tile.draw(*window);
        }
    }
    
    sf::Vector2i mousePos = sf::Mouse::getPosition(*window);
    sf::Vector2f worldPos = window->mapPixelToCoords(mousePos);
    bool playerHovered = false;

    sf::RectangleShape infoBackground(sf::Vector2f(200, 300));
    infoBackground.setFillColor(sf::Color(200, 200, 200, 150));

    for (const auto& player : players) {
        float tileX = (player.x - player.y) * (tileSize + spacing) / 2 + offsetX + 175;
        float tileY = (player.x + player.y) * (tileSize + spacing) / 4 + offsetY + 25;

        sf::Sprite spriteCopy = player.sprite;
        spriteCopy.setScale(3.5f, 3.5f);
        spriteCopy.setPosition(tileX, tileY);
        window->draw(spriteCopy);

        sf::FloatRect playerBounds = spriteCopy.getGlobalBounds();

        if (playerBounds.contains(worldPos)) {
            playerInfoText.setString("ID: " + std::to_string(player.id) + 
                                     "\nTeam: " + player.teamName + 
                                     "\nLevel: " + std::to_string(player.level) +
                                     "\nResources:" +
                                     "\nFood: " + std::to_string(player.inventory.food) +
                                     "\nLinemate: " + std::to_string(player.inventory.linemate) +
                                     "\nDeraumere: " + std::to_string(player.inventory.deraumere) +
                                     "\nSibur: " + std::to_string(player.inventory.sibur) + 
                                     "\nMendiane: " + std::to_string(player.inventory.mendiane) + 
                                     "\nPhiras: " + std::to_string(player.inventory.phiras) + 
                                     "\nThystame: " + std::to_string(player.inventory.thystame));
            playerInfoText.setPosition(worldPos.x + 20, worldPos.y + 20);
            infoBackground.setPosition(worldPos.x + 10, worldPos.y + 10);
            playerHovered = true;
        }
    }

    if (playerHovered) {
        window->draw(infoBackground);
        window->draw(playerInfoText);
    }
}

void get_tiles_data(sf::TcpSocket* socket) {
    std::string message = "mct\n";
    if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
        std::cerr << "Failed to send message" << std::endl;
        return;
    }
}

void get_map_size(sf::TcpSocket* socket, mapdata_t* map) {
    std::string message = "msz\n";
    if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
        std::cerr << "Failed to send msz message" << std::endl;
        return;
    }
    std::cout << "Sent: " << message << std::endl;

    char buffer[1000024];
    std::size_t received;
    sf::Socket::Status receiveStatus = socket->receive(buffer, sizeof(buffer) - 1, received);
    if (receiveStatus == sf::Socket::Done) {
        buffer[received] = '\0';
        std::cout << "Received from server in msz function: " << buffer << std::endl;

        std::istringstream iss(buffer);
        std::string command;
        iss >> command;
        if (command == "msz") {
            int x, y;
            iss >> x >> y;
            map->width = x;
            map->height = y;
            map->tiles.resize(map->height, std::vector<TileData>(map->width));
            std::cout << "Map size set to " << x << " x " << y << std::endl;
        }
    } else {
        std::cerr << "Failed to receive data from server" << std::endl;
    }
}

void send_ppo_message(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
    for (const auto& player : players) {
        std::string message = "ppo " + std::to_string(player.id) + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message for player ID " << player.id << std::endl;
            return;
        }
    }
}

void send_plv_message(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
    for (const auto& player : players) {
        std::string message = "plv " + std::to_string(player.id) + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message for $player ID " << player.id << std::endl;
            return;
        }
    }
}

void send_pin_message(sf::TcpSocket* socket, const std::vector<PlayerData>& players) {
    for (const auto& player : players) {
        std::string message = "pin " + std::to_string(player.id) + "\n";
        if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
            std::cerr << "Failed to send message for $player ID " << player.id << std::endl;
            return;
        }
    }
}


void parse_tna_message(const std::string& message, TeamData* teamData) {
    std::istringstream stream(message);
    std::string command, teamName;

    stream >> command;
    if (command == "tna") {
        while (stream >> teamName) {
            teamData->teamNames.push_back(teamName);
        }
    }
    std::cout << "Team Names:\n";
    for (const std::string& name : teamData->teamNames) {
        std::cout << name << "\n";
    }
}

std::vector<PlayerData>::iterator findPlayerById(std::vector<PlayerData>& players, int id) {
    return std::find_if(players.begin(), players.end(), [id](const PlayerData& player) {
        return player.id == id;
    });
}

void parse_pin_message(const std::string& command, std::vector<PlayerData>& players) {
    std::istringstream iss(command);
    std::string token;
    std::vector<std::string> tokens;

    while (iss >> token) {
        tokens.push_back(token);
    }

    int id = std::stoi(tokens[1]);
    int x = std::stoi(tokens[2]);
    int y = std::stoi(tokens[3]);

    Resources inventory;
    inventory.food = std::stoi(tokens[4]);
    inventory.linemate = std::stoi(tokens[5]);
    inventory.deraumere = std::stoi(tokens[6]);
    inventory.sibur = std::stoi(tokens[7]);
    inventory.mendiane = std::stoi(tokens[8]);
    inventory.phiras = std::stoi(tokens[9]);
    inventory.thystame = std::stoi(tokens[10]);

    auto it = findPlayerById(players, id);

    if (it != players.end()) {
        it->x = x;
        it->y = y;
        it->inventory = inventory;
    } else {
        PlayerData newPlayer;
        newPlayer.id = id;
        newPlayer.x = x;
        newPlayer.y = y;
        newPlayer.inventory = inventory;
        players.push_back(newPlayer);
    }
     for (const auto& player : players) {
        std::cout << "Player ID: " << player.id << std::endl;
        std::cout << "Position: (" << player.x << ", " << player.y << ")" << std::endl;
        std::cout << "Resources: " << std::endl;
        std::cout << "  Food: " << player.inventory.food << std::endl;
        std::cout << "  Linemate: " << player.inventory.linemate << std::endl;
        std::cout << "  Deraumere: " << player.inventory.deraumere << std::endl;
        std::cout << "  Sibur: " << player.inventory.sibur << std::endl;
        std::cout << "  Mendiane: " << player.inventory.mendiane << std::endl;
        std::cout << "  Phiras: " << player.inventory.phiras << std::endl;
        std::cout << "  Thystame: " << player.inventory.thystame << std::endl;
    }
}


void send_tna(sf::TcpSocket* socket) {
    std::string message = "tna\n";
    if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
        std::cerr << "Failed to send team name request" << std::endl;
        return;
    }
}

int gui_server(const std::string& machine, unsigned short port, mapdata_t* map) {
    sf::TcpSocket socket;
    sf::Socket::Status status = socket.connect(machine, port);
    TeamData teamData;
    std::vector<PlayerData> players;
    if (status != sf::Socket::Done) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }

    if (socket.send("GUI\n", 4) != sf::Socket::Done) {
        std::cerr << "Failed to send GUI message" << std::endl;
        return -1;
    }
    std::cout << "GUI message sent successfully" << std::endl;

    sf::sleep(sf::milliseconds(500));

    char initialBuffer[1024];
    std::size_t initialReceived;
    status = socket.receive(initialBuffer, sizeof(initialBuffer) - 1, initialReceived);
    if (status == sf::Socket::Done) {
        initialBuffer[initialReceived] = '\0';
        std::cout << "Initial server response: " << initialBuffer << std::endl;
    }

    get_map_size(&socket, map);
    send_tna(&socket);
    sf::sleep(sf::milliseconds(500));
    get_tiles_data(&socket);

    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "SFML Client");
    sf::View view = window.getDefaultView();

    const float moveSpeed = 300.0f;
    const float zoomFactor = 1.1f;
    sf::Clock clock;

    auto textures = loadResourceTextures();

    sf::SocketSelector selector;
    selector.add(socket);

    sf::Clock messageClock;
    const sf::Time messageInterval = sf::seconds(5);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return 0;
            }
        }

        float deltaTime = clock.restart().asSeconds();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            view.move(0, -moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            view.move(0, moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            view.move(-moveSpeed * deltaTime, 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            view.move(moveSpeed * deltaTime, 0);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Add)) {
            view.zoom(1.0f / zoomFactor);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Subtract)) {
            view.zoom(zoomFactor);
        }

        window.clear(sf::Color::White);
        window.setView(window.getDefaultView());
        fillScreenWithSprite(&window);

        window.setView(view);

        if (selector.wait(sf::milliseconds(100))) {
            if (selector.isReady(socket)) {
                char buffer[1000000];
                std::size_t received;
                sf::Socket::Status receiveStatus = socket.receive(buffer, sizeof(buffer) - 1, received);
                if (receiveStatus == sf::Socket::Done) {
                    buffer[received] = '\0';
                    std::istringstream iss(buffer);
                    std::vector<std::string> messages;
                    std::string msg;
                    while (std::getline(iss, msg)) {
                        if (!msg.empty()) {
                            messages.push_back(msg);
                        }
                    }
                    handle_server_messages(messages, map, textures, &teamData, players);
                } else if (receiveStatus != sf::Socket::NotReady) {
                    window.close();
                    return 0;
                }
            }
        }
        if (start_ppo == true) {
            if (messageClock.getElapsedTime() >= messageInterval) {
                send_ppo_message(&socket, players);
                sf::sleep(sf::milliseconds(500));
                send_pin_message(&socket, players);
                sf::sleep(sf::milliseconds(500));
                send_plv_message(&socket, players);
                sf::sleep(sf::milliseconds(500));
                messageClock.restart();
            }
        }

        if (map->width > 0 && map->height > 0) {
            draw_map(&window, map, textures, players);
        }
        window.display();
    }
    return 0;
}
