#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Window with View Movement and Zoom");

    sf::View view = window.getDefaultView();

    const float moveSpeed = 200.0f;
    const float zoomFactor = 1.1f;

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();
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

        sf::RectangleShape rectangle(sf::Vector2f(100, 100));
        rectangle.setFillColor(sf::Color::Green);
        rectangle.setPosition(350, 250);
        window.draw(rectangle);

        window.display();
    }

    return 0;
}
