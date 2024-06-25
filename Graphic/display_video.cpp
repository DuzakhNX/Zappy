#include "input.hpp"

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
