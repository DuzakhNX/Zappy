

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
