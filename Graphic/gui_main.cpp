
#include "header.hpp"

int gui_server()
{
    sf::TcpSocket socket;
    sf::Socket::Status status = socket.connect("127.0.0.1", 8080);
    if (status != sf::Socket::Done) {
        std::cerr << "Connection failed" << std::endl;
        return -1;
    }

    std::cout << "Connected to server" << std::endl;

    std::string message = "Hello from client";
    if (socket.send(message.c_str(), message.size()) != sf::Socket::Done) {
        std::cerr << "Failed to send message" << std::endl;
        return -1;
    }

    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "SFML Client");

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        window.clear(sf::Color::Black);

        sf::Font font;
        if (!font.loadFromFile("font/font.ttf")) {
        }

        sf::Text text("Welcome to Zappy", font, 30);
        text.setFillColor(sf::Color::White);
        text.setPosition(WIN_WIDTH / 2 , WIN_HEIGHT / 2);

        window.draw(text);
        window.display();


        char buffer[1024];
        std::size_t received;
        if (socket.receive(buffer, sizeof(buffer), received) == sf::Socket::Done) {
            buffer[received] = '\0';
            std::cout << "Received from server: " << buffer << std::endl;

            if (strcmp(buffer, "draw map") == 0) {
                playVideo(window);
            }
        }
    }

    return 0;
}
