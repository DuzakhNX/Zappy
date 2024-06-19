#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

int main() {
    // Create a window
    sf::RenderWindow window(sf::VideoMode(800, 600), "SFML Window with View Movement and Zoom");

    // Create a view
    sf::View view = window.getDefaultView();

    // Movement and zoom factors
    const float moveSpeed = 200.0f; // units per second
    const float zoomFactor = 1.1f;

    // Clock for delta time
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

        // Get delta time
        float deltaTime = clock.restart().asSeconds();

        // Handle keyboard input for view movement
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

        // Handle keyboard input for view zoom
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            view.zoom(1.0f / zoomFactor);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            view.zoom(zoomFactor);
        }

        // Set the view
        window.setView(view);

        // Clear the window
        window.clear(sf::Color::Black);

        // Draw everything here
        // For example, you can draw a rectangle to see the effect of zoom and movement
        sf::RectangleShape rectangle(sf::Vector2f(100, 100));
        rectangle.setFillColor(sf::Color::Green);
        rectangle.setPosition(350, 250); // Center the rectangle
        window.draw(rectangle);

        // Display the window
        window.display();
    }

    return 0;
}
