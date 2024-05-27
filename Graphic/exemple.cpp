/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** exemple.cpp
*/


//#include "header.hpp"
#include "input.hpp"
Contenter contenter;

Vector2i heroAnim(0, Down);

void checkBtn()
{
    if (!contenter.needResetAnim) {

        if (contenter.input.getButton().left == true) {
            heroAnim.y = Left;
            contenter.heroSprite.move(-WALK_SPEED, 0);
            contenter.heroIdle = false;

        } else if (contenter.input.getButton().right == true) {
            heroAnim.y = Right;
            contenter.heroSprite.move(WALK_SPEED, 0);
            contenter.heroIdle = false;

        } else if (contenter.input.getButton().up == true) {
            heroAnim.y = Up;
            contenter.heroSprite.move(0, -WALK_SPEED);
            contenter.heroIdle = false;

        } else if (contenter.input.getButton().down == true) {
            heroAnim.y = Down;
            contenter.heroSprite.move(0, WALK_SPEED);
            contenter.heroIdle = false;

        } else {
            contenter.heroIdle = true;
        }

        if (contenter.input.getButton().attack == true) {
            contenter.needResetAnim = true;
            heroAnim.x = 0;
            heroAnim.y += 4;
        }
    }
    
    if (contenter.input.getButton().escape == true) {
        contenter.window.close();
    }
}

void animPlayer()
{
    contenter.heroSprite.setTextureRect(IntRect(heroAnim.x * SPRITE_SIZE, heroAnim.y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE));
    if (contenter.heroAnimClock.getElapsedTime().asSeconds() > 0.1f) {

        if (static_cast<unsigned int>(heroAnim.x * SPRITE_SIZE) >= contenter.heroTexture.getSize().x - SPRITE_SIZE) {
            heroAnim.x = 0;
            if (contenter.needResetAnim) {
                contenter.needResetAnim = false;
                heroAnim.y -= 4;
            }

        } else {
            if (!contenter.heroIdle || contenter.needResetAnim) {
                heroAnim.x++;
            }
        }
        contenter.heroAnimClock.restart();
    }
}

int main()
{
    contenter.window.create(VideoMode(WIN_WIDTH, WIN_HEIGHT), "Joel's C++ game graphics");

    contenter.window.setVerticalSyncEnabled(true);

    if (!contenter.heroTexture.loadFromFile("images/hero_sheet_blue.png"))
        cout << "Erreur chargement texture hero" << endl;
    
    contenter.heroSprite.setTexture(contenter.heroTexture);
    //contenter.heroSprite.setTextureRect(IntRect(heroAnim.x * SPRITE_SIZE, heroAnim.y * SPRITE_SIZE, SPRITE_SIZE, SPRITE_SIZE));

    while (contenter.window.isOpen()) {
        Event event;
        while (contenter.window.pollEvent(event)) {

           contenter.input.inputHandler(event, contenter.window);
        }
        checkBtn();
        animPlayer();

        contenter.window.clear(Color::Black);

        contenter.window.draw(contenter.heroSprite);

        contenter.window.display();
    }
    return 0;
}

