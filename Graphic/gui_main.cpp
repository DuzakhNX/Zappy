
/*#include "header.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <cstring>
#include "tiles.hpp"

std::unordered_map<std::string, sf::Texture> loadResourceTextures() {
    std::unordered_map<std::string, sf::Texture> textures;

    const std::vector<std::pair<std::string, std::string>> resourceFiles = {
        {"food", "images/food1.png"},
        {"linemate", "images/linemate.png"},
        {"deraumere", "images/deraumere.png"},
        {"sibur", "images/sibur.png"},
        {"mendiane", "images/mendiane.png"},
        {"phiras", "images/phiras.png"},
        {"thystame", "images/thystame.png"}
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


void parse_bct_message(const std::string& message, mapdata_t *mapData) {
    std::istringstream stream(message);
    std::string command;
    int x, y;
    Resources resources;

    stream >> command >> x >> y >> resources.food >> resources.linemate >> resources.deraumere
           >> resources.sibur >> resources.mendiane >> resources.phiras >> resources.thystame;

    if (command == "bct" && x >= 0 && x < mapData->width && y >= 0 && y < mapData->height) {
        mapData->tiles[y][x].resources = resources;
        log_tile_resources(x, y, resources);
    }
}

void handle_server_messages(const std::vector<std::string>& messages, mapdata_t *mapData) {
    for (const std::string& message : messages) {
        if (message.substr(0, 3) == "bct") {
            parse_bct_message(message, mapData);
        }
    }
}

void handle_server_messages(const std::vector<std::string>& messages, mapdata_t* mapData,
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
        }
    }
}

void draw_map(sf::RenderWindow* window, mapdata_t* mapData,
    const std::unordered_map<std::string, sf::Texture>& textures) {
    const int tileSize = 20; // Size of the tile
    const int spacing = 500; // Spacing between tiles
    sf::Texture tileTexture;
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
}

void sendMessageAfterDelay(sf::TcpSocket* socket, mapdata_t* map) {
    std::string message = "mct\n";
    if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
        std::cerr << "Failed to send message" << std::endl;
        return;
    }

    std::size_t received;
    char buffer[1000000];
    sf::Socket::Status receiveStatus = socket->receive(buffer, sizeof(buffer) - 1, received);
    if (receiveStatus == sf::Socket::Done) {
        buffer[received] = '\0';
        std::cout << "Received from server: " << buffer << std::endl;

        std::istringstream iss(buffer);
        std::vector<std::string> messages;
        std::string msg;
        while (std::getline(iss, msg)) {
            if (!msg.empty()) {
                messages.push_back(msg);
            }
        }

        handle_server_messages(messages, map);
    } else {
        std::cerr << "Failed to receive data from server" << std::endl;
    }
}

void get_map_size(sf::TcpSocket *socket, mapdata_t *map) {
    std::string message = "msz\n";
    socket->send(message.c_str(), message.size());

    char buffer[1000024];
    std::size_t received;
    sf::Socket::Status receiveStatus = socket->receive(buffer, sizeof(buffer) - 1, received);
    if (receiveStatus == sf::Socket::Done) {
        buffer[received] = '\0';
        std::cout << "Received from server: " << buffer << std::endl;
        std::istringstream iss(buffer);
        std::string command;
        iss >> command;
        if (command == "msz") {
            int x, y;
            iss >> x >> y;
            map->width = x;
            map->height = y;
            map->tiles.resize(map->height, std::vector<TileData>(map->width));
        }
    }
}

int gui_server(const std::string& machine, unsigned short port, mapdata_t *map) {
    sf::TcpSocket socket;
    sf::Socket::Status status = socket.connect(machine, port);
    if (status != sf::Socket::Done) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }

    // Send GUI message
    if (socket.send("GUI\n", 4) != sf::Socket::Done) {
        std::cerr << "Failed to send GUI message" << std::endl;
        return -1;
    }
    std::cout << "Connected to server" << std::endl;

    // Request map size
    get_map_size(&socket, map);

    // Wait a short period to ensure the server has processed the previous messages
    sf::sleep(sf::milliseconds(500));

    // Send the mct message to get the map content
    sendMessageAfterDelay(&socket, map);
    
    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "SFML Client");
    sf::View view = window.getDefaultView();

    const float moveSpeed = 200.0f;
    const float zoomFactor = 1.1f;
    sf::Clock clock;

    auto textures = loadResourceTextures();

    TeamData teamData;
    std::vector<PlayerData> players;
    Board board;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return 0;
            }
        }

        float deltaTime = clock.restart().asSeconds();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
            view.move(0, -moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
            view.move(0, moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            view.move(-moveSpeed * deltaTime, 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            view.move(moveSpeed * deltaTime, 0);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            view.zoom(1.0f / zoomFactor);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            view.zoom(zoomFactor);
        }

        window.clear(sf::Color::White);
        window.setView(window.getDefaultView());
        fillScreenWithSprite(&window);

        window.setView(view);

        if (map->width > 0 && map->height > 0) {
            draw_map(&window, map, textures);
        }
        window.display();
    }
    return 0;
}
*/

#include "header.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <cstring>
#include "tiles.hpp"

std::unordered_map<std::string, sf::Texture> loadResourceTextures() {
    std::unordered_map<std::string, sf::Texture> textures;

    const std::vector<std::pair<std::string, std::string>> resourceFiles = {
        {"food", "images/food1.png"},
        {"linemate", "images/linemate.png"},
        {"deraumere", "images/deraumere.png"},
        {"sibur", "images/sibur.png"},
        {"mendiane", "images/mendiane.png"},
        {"phiras", "images/phiras.png"},
        {"thystame", "images/thystame.png"}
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


void parse_bct_message(const std::string& message, mapdata_t *mapData) {
    std::istringstream stream(message);
    std::string command;
    int x, y;
    Resources resources;

    stream >> command >> x >> y >> resources.food >> resources.linemate >> resources.deraumere
           >> resources.sibur >> resources.mendiane >> resources.phiras >> resources.thystame;

    if (command == "bct" && x >= 0 && x < mapData->width && y >= 0 && y < mapData->height) {
        mapData->tiles[y][x].resources = resources;
        log_tile_resources(x, y, resources);
    }
}

void handle_server_messages(const std::vector<std::string>& messages, mapdata_t *mapData) {
    for (const std::string& message : messages) {
        if (message.substr(0, 3) == "bct") {
            parse_bct_message(message, mapData);
        }
    }
}

void handle_server_messages(const std::vector<std::string>& messages, mapdata_t* mapData,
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
        }
    }
}

void draw_map(sf::RenderWindow* window, mapdata_t* mapData,
    const std::unordered_map<std::string, sf::Texture>& textures) {
    const int tileSize = 20; // Size of the tile
    const int spacing = 500; // Spacing between tiles
    sf::Texture tileTexture;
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
}

void sendMessageAfterDelay(sf::TcpSocket* socket, mapdata_t* map) {
    //sf::sleep(sf::milliseconds(500));
    std::string message = "mct\n";
    if (socket->send(message.c_str(), message.size()) != sf::Socket::Done) {
        std::cerr << "Failed to send message" << std::endl;
        return;
    }

    std::size_t received;
    char buffer[1000000];
    sf::Socket::Status receiveStatus = socket->receive(buffer, sizeof(buffer) - 1, received);
    if (receiveStatus == sf::Socket::Done) {
        buffer[received] = '\0';
        std::cout << "Received from server in send message after delay function: " << buffer << std::endl;

        std::istringstream iss(buffer);
        std::vector<std::string> messages;
        std::string msg;
        while (std::getline(iss, msg)) {
            if (!msg.empty()) {
                messages.push_back(msg);
            }
        }

        handle_server_messages(messages, map);
    } else {
        std::cerr << "Failed to receive data from server" << std::endl;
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

/*void get_map_size(sf::TcpSocket *socket, mapdata_t *map) {
    std::string message = "msz\n";
    socket->send(message.c_str(), message.size());
    //std::cout << "Sent: " << message << std::endl;

    //sf::sleep(sf::milliseconds(500));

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
*/
int gui_server(const std::string& machine, unsigned short port, mapdata_t *map) {
    sf::TcpSocket socket;
    sf::Socket::Status status = socket.connect(machine, port);
    if (status != sf::Socket::Done) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }

    if (socket.send("GUI\n", 4) != sf::Socket::Done) {
        std::cerr << "Failed to send GUI message" << std::endl;
        return -1;
    }
    std::cout << "gui sent successfully" << std::endl;

    sf::sleep(sf::milliseconds(500));

    char initialBuffer[1024];
    std::size_t initialReceived;
    status = socket.receive(initialBuffer, sizeof(initialBuffer) - 1, initialReceived);
    if (status == sf::Socket::Done) {
        initialBuffer[initialReceived] = '\0';
        std::cout << "Initial server response: " << initialBuffer << std::endl;
    }


    get_map_size(&socket, map);
    std::cout << "msz sent successfully yes" << std::endl;
    //sf::sleep(sf::milliseconds(500));

    sendMessageAfterDelay(&socket, map);
    
    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "SFML Client");
    sf::View view = window.getDefaultView();

    const float moveSpeed = 200.0f;
    const float zoomFactor = 1.1f;
    sf::Clock clock;

    auto textures = loadResourceTextures();

    TeamData teamData;
    std::vector<PlayerData> players;
    Board board;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return 0;
            }
        }

        float deltaTime = clock.restart().asSeconds();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
            view.move(0, -moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
            view.move(0, moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            view.move(-moveSpeed * deltaTime, 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            view.move(moveSpeed * deltaTime, 0);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            view.zoom(1.0f / zoomFactor);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            view.zoom(zoomFactor);
        }

        window.clear(sf::Color::White);
        window.setView(window.getDefaultView());
        fillScreenWithSprite(&window);

        window.setView(view);

        if (map->width > 0 && map->height > 0) {
            draw_map(&window, map, textures);
        }
        window.display();
    }
    return 0;
}

/*void get_map_size(sf::TcpSocket *socket, mapdata_t *map) {
    std::string message = "msz\n";
    socket->send(message.c_str(), message.size());

    char buffer[1000024];
    std::size_t received;
    sf::Socket::Status receiveStatus = socket->receive(buffer, sizeof(buffer) - 1, received);
    if (receiveStatus == sf::Socket::Done) {
        buffer[received] = '\0';
        std::cout << "Received from server: " << buffer << std::endl;
        std::istringstream iss(buffer);
        std::string command;
        iss >> command;
        if (command == "msz") {
            int x, y;
            iss >> x >> y;
            map->width = x;
            map->height = y;
            map->tiles.resize(map->height, std::vector<TileData>(map->width));
        }
    }
}

int gui_server(const std::string& machine, unsigned short port, mapdata_t *map) {
    sf::TcpSocket socket;
    sf::Socket::Status status = socket.connect(machine, port);
    if (status != sf::Socket::Done) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }

    if (socket.send("GUI\n", 4) != sf::Socket::Done) {
        std::cerr << "Failed to send GUI message" << std::endl;
        return -1;
    }
    std::cout << "Connected to server yes" << std::endl;

    get_map_size(&socket, map);
    std::cout << "msz sent successfully yes" << std::endl;
    sf::sleep(sf::milliseconds(500));

    sendMessageAfterDelay(&socket, map);
    
    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "SFML Client");
    sf::View view = window.getDefaultView();

    const float moveSpeed = 200.0f;
    const float zoomFactor = 1.1f;
    sf::Clock clock;

    auto textures = loadResourceTextures();

    TeamData teamData;
    std::vector<PlayerData> players;
    Board board;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return 0;
            }
        }

        float deltaTime = clock.restart().asSeconds();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
            view.move(0, -moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
            view.move(0, moveSpeed * deltaTime);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            view.move(-moveSpeed * deltaTime, 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            view.move(moveSpeed * deltaTime, 0);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            view.zoom(1.0f / zoomFactor);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            view.zoom(zoomFactor);
        }

        window.clear(sf::Color::White);
        window.setView(window.getDefaultView());
        fillScreenWithSprite(&window);

        window.setView(view);

        if (map->width > 0 && map->height > 0) {
            draw_map(&window, map, textures);
        }
        window.display();
    }
    return 0;
}
*/