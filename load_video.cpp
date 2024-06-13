#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <vector>
#include <string>
#include <iostream>

// Constants for window dimensions
const int WIN_WIDTH = 1248;
const int WIN_HEIGHT = 1024;

// Function to play video
void playVideo(sf::RenderWindow& window, const std::vector<std::string>& imagePaths, float frameRate) {
    sf::Clock clock;
    sf::Time frameDuration = sf::seconds(1.0f / frameRate);

    size_t currentFrame = 0;
    size_t totalFrames = imagePaths.size();

    while (window.isOpen() && currentFrame < totalFrames) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        if (clock.getElapsedTime() >= frameDuration) {
            // Load the current frame
            sf::Texture texture;
            if (!texture.loadFromFile(imagePaths[currentFrame])) {
                std::cerr << "Error loading image: " << imagePaths[currentFrame] << std::endl;
                continue;
            }
            sf::Sprite sprite(texture);
            sprite.setPosition((WIN_WIDTH - texture.getSize().x) / 2, (WIN_HEIGHT - texture.getSize().y) / 2);

            // Clear window and draw the frame
            window.clear();
            window.draw(sprite);
            window.display();

            // Move to the next frame and reset the clock
            currentFrame++;
            clock.restart();
        }
    }
}

// Function to display loading animation
void displayLoading(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("Graphic/font.ttf")) {
        std::cerr << "Error loading font" << std::endl;
        return;
    }

    sf::Text loadingText;
    loadingText.setFont(font);
    loadingText.setCharacterSize(24);
    loadingText.setFillColor(sf::Color::Black);

    sf::Clock clock;
    sf::Time dotInterval = sf::seconds(0.5f);
    int dotCount = 0;

    sf::Clock loadingClock;
    while (window.isOpen() && loadingClock.getElapsedTime().asSeconds() < 5.0f) { // Simulate a 5-second loading time
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        if (clock.getElapsedTime() >= dotInterval) {
            dotCount = (dotCount + 1) % 4; // Cycle through 0, 1, 2, 3
            clock.restart();
        }

        std::string dots(dotCount, '.');
        loadingText.setString("Loading" + dots);
        loadingText.setPosition(WIN_WIDTH - loadingText.getGlobalBounds().width - 10, WIN_HEIGHT - loadingText.getGlobalBounds().height - 10);

        window.clear(sf::Color::White);
        window.draw(loadingText);
        window.display();
    }
}

// Function to display final message
void displayFinalMessage(sf::RenderWindow& window) {
    sf::Font font;
    if (!font.loadFromFile("Graphic/font.ttf")) {
        std::cerr << "Error loading font" << std::endl;
        return;
    }

    sf::Text finalText;
    finalText.setFont(font);
    finalText.setCharacterSize(48);
    finalText.setFillColor(sf::Color::Black);
    finalText.setString("Loading Complete!");
    finalText.setPosition((WIN_WIDTH - finalText.getGlobalBounds().width) / 2, (WIN_HEIGHT - finalText.getGlobalBounds().height) / 2);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        window.clear(sf::Color::White);
        window.draw(finalText);
        window.display();
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(WIN_WIDTH, WIN_HEIGHT), "Video Player with Loading");

    // Example image paths (replace with your actual image paths)
    std::vector<std::string> imagePaths = {
        "Graphic/splash_screen/OIP1.png",
        "Graphic/splash_screen/OIP2.png",
        "Graphic/splash_screen/OIP3.jpg",
        "Graphic/splash_screen/OIP4.png",
        "Graphic/splash_screen/OIP5.png",
        // Add more image paths as needed
    };

    float frameRate = 24.0f; // Set the frame rate (frames per second)

    // Play video
    playVideo(window, imagePaths, frameRate);

    // Display loading animation
    displayLoading(window);

    // Display final message
    displayFinalMessage(window);

    return 0;
}
