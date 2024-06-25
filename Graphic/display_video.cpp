#include "input.hpp"

void playVideo(sf::RenderWindow& window)
{
    window.clear(Color::Black);
    sf::Clock clock;
    std::vector<std::string> imagePaths = {
        "splash_screen/OIP1.png",
        "splash_screen/OIP2.png",
        "splash_screen/OIP3.jpg",
        "splash_screen/OIP5.png",
        "splash_screen/OIP4.png",
    };
    float frameRate = 24.0f;
    sf::Time frameDuration = sf::seconds(25.0f / frameRate);

    size_t currentFrame = 0;
    size_t totalFrames = imagePaths.size();

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        if (currentFrame == totalFrames) {
            //displayLoading(window);
        }

        if (clock.getElapsedTime() >= frameDuration) {
            sf::Texture texture;
            if (!texture.loadFromFile(imagePaths[currentFrame])) {
                std::cerr << "Error loading image: " << imagePaths[currentFrame] << std::endl;
                continue;
            }
            sf::Sprite sprite(texture);
            sprite.setPosition((WIN_WIDTH - texture.getSize().x) / 2, (WIN_HEIGHT - texture.getSize().y) / 2);
            window.clear();
            window.draw(sprite);
            window.display();
            currentFrame++;
            clock.restart();
        }
    }
}
