# <span style="font-family: 'Times New Roman', Times, serif; color:red">GUI

## <span style="font-family: 'Times New Roman', Times, serif;">Introduction
The graphical client allows users to visually observe the game world and the actions of the players.

## <span style="font-family: 'Times New Roman', Times, serif;">Code
#### <span style="font-family: 'Times New Roman', Times, serif;">*display_video.cpp*
This function displays a series of images to be displayed in the game world as video.

```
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

```
This display_video has ot been use anymore in the final programme but still there cause it can be useful for future updated or bonus.

#### <span style="font-family: 'Times New Roman', Times, serif; color:green">*/images/*

This is the folder that contains all the images, assets that has been used in the project.


#### <span style="font-family: 'Times New Roman', Times, serif; color:green">*/fonter/ & /font/*

These two folders contain the fonts used to display text in the game world.


