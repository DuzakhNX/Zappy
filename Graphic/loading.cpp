#include "input.hpp"

void displayLoading(sf::RenderWindow& window)
{
    window.clear(Color::Black);
    sf::Font font;
    if (!font.loadFromFile("font/font.ttf")) {
        std::cerr << "Error loading font" << std::endl;
        exit(0);
    }

    sf::Text loadingText;
    loadingText.setFont(font);
    loadingText.setCharacterSize(24);
    loadingText.setFillColor(sf::Color::Black);

    sf::Clock clock;
    sf::Time dotInterval = sf::seconds(0.5f);
    int dotCount = 0;

    bool loading = true;
    while (window.isOpen() && loading) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        if (clock.getElapsedTime() >= dotInterval) {
            dotCount = (dotCount + 1) % 4;
            clock.restart();
        }

        std::string dots(dotCount, '.');
        loadingText.setString("Loading " + dots);
        loadingText.setPosition(WIN_WIDTH - loadingText.getGlobalBounds().width - 40, WIN_HEIGHT - loadingText.getGlobalBounds().height - 25);

        window.clear(sf::Color::White);
        window.draw(loadingText);
        window.display();
        static sf::Clock loadingClock;
        if (loadingClock.getElapsedTime().asSeconds() > 2.0f) {
             loading = false;
        }
    }
   // draw_map(window, mapData);
}
