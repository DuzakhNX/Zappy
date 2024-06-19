
#include "header.hpp"
#include <sstream>

int gui_server(const std::string& machine, unsigned short port, mapdata_t *map) {
    sf::TcpSocket socket;
    sf::Socket::Status status = socket.connect(machine, port);
    if (status != sf::Socket::Done) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }

    std::cout << "Connected to server" << std::endl;

    std::string message = "msz\n";
    if (socket.send(message.c_str(), message.size()) != sf::Socket::Done) {
        std::cerr << "Failed to send message" << std::endl;
        return -1;
    }

    socket.setBlocking(false);

    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "SFML Client");
    bool mapReceived = false;
    sf::View view = window.getDefaultView();

    const float moveSpeed = 200.0f;
    const float zoomFactor = 1.1f;
    sf::Clock clock;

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
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
            view.move(-moveSpeed * deltaTime, 0);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
            view.move(moveSpeed * deltaTime, 0);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            view.zoom(1.0f / zoomFactor);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            view.zoom(zoomFactor);
        }

        window.setView(view);
        window.clear(sf::Color::Black);

        char buffer[1024];
        std::size_t received;
        sf::Socket::Status receiveStatus = socket.receive(buffer, sizeof(buffer), received);
        if (receiveStatus == sf::Socket::Done) {
            buffer[received] = '\0';
            std::cout << "Received from server: " << buffer << std::endl;

            if (strncmp(buffer, "msz", 3) == 0) {
                std::istringstream iss(buffer);
                std::string command;
                int x, y;
                iss >> command >> x >> y;
                
                map->width = x;
                map->height = y;
                mapReceived = true;
            }
        } else if (receiveStatus != sf::Socket::NotReady) {
            std::cerr << "Error receiving data from server" << std::endl;
            window.close();
            return -1;
        }

        if (mapReceived) {
            draw_map(&window, map);
        }

        window.display();
    }

    return 0;
}