# <span style="font-family: 'Times New Roman', Times, serif; color:red">GUI

## <span style="font-family: 'Times New Roman', Times, serif;">Introduction
The graphical client allows users to visually observe the game world and the actions of the players.

## <span style="font-family: 'Times New Roman', Times, serif;">Code
#### <span style="font-family: 'Times New Roman', Times, serif; color:orange">*display_video.cpp*
This function displays a series of images to be displayed in the game world as video.
This display_video has not been use anymore in the final programme but still there cause it can be useful for future updated or bonus.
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


#### <span style="font-family: 'Times New Roman', Times, serif; color:orange">*Makefile*
The makefile of the graphics part of the programme
```
##
## EPITECH PROJECT, 2022
## Makefile
## File description:
## Makefile
##

SRC	=	exemple.cpp	\
		input.cpp	\
		gui_main.cpp	\
		display_video.cpp	\
		loading.cpp	\
		tiles.cpp

CPPFLAGS = -std=c++20 -Wall -Wextra -Werror

OBJ	=	$(SRC:.cpp=.o)

NAME	=	zappy_gui

all:	$(NAME)

$(NAME):	$(OBJ)
	g++ $(CPPFLAGS) -o $(NAME) $(OBJ) -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network
clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)
	rm -f *~
	rm -f *#
	rm -f unit_tests
	rm -f *.gcda
	rm -f *.gcno
	find . -name "*.o" -type f -delete

re:	fclean	all
```


#### <span style="font-family: 'Times New Roman', Times, serif; color:orange">*input.cpp*
This function has been added at the beginning to manage the player sprite by managing it
with the following function
```
/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** input.cpp
*/

#include "input.hpp"

Input::Input()
{
    button.left = button.right = button.up = button.down = button.escape = button.attack = false;
}

Input::~Input() {}

Input::Button Input::getButton(void) const
{
    return button;
}
    
void Input::inputHandler(Event event, RenderWindow &window) 
{
    if (event.type == Event::Closed) {
        window.close();
    }

    if (event.type == Event::KeyPressed) {
        
        switch (event.key.code) {

        case Keyboard::Escape :
            button.escape = true;
            break;
        
        case Keyboard::Left :
            button.left = true;
            break;
        
        case Keyboard::Right :
            button.right = true;
            break;
        
        case Keyboard::Up :
            button.up = true;
            break;
        
        case Keyboard::Down :
            button.down = true;
            break;
        
        default:
            break;
        }
    }


    if (event.type == Event::KeyReleased) {
        switch (event.key.code)
        {
        case Keyboard::Escape :
            button.escape = false;
            break;
        
        case Keyboard::Left :
            button.left = false;
            break;
        
        case Keyboard::Right :
            button.right = false;
            break;
        
        case Keyboard::Up :
            button.up = false;
            break;
        
        case Keyboard::Down :
            button.down = false;
            break;
        
        default:
            break;
        }
    }

    if (event.type == Event::MouseButtonPressed) {

        if (event.mouseButton.button == Mouse::Left) {
            button.attack = true;
        }

    } 

    if (event.type == Event::MouseButtonReleased) {

        if (event.mouseButton.button == Mouse::Left) {
            button.attack = false;
        }

    } 
}
```


## <span style="font-family: 'Times New Roman', Times, serif; color:green">Folders

#### <span style="font-family: 'Times New Roman', Times, serif; color:green">*/images/*

This is the folder that contains all the images, assets that has been used in the project.


#### <span style="font-family: 'Times New Roman', Times, serif; color:green">*/fonter/ & /font/*

These two folders contain the fonts used to display text in the game world.

#### <span style="font-family: 'Times New Roman', Times, serif; color:green">*/splash_screen*

This folder contains the images that has been used in the display_video function

