/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** header.hpp
*/
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <utility>

const int WIN_WIDTH = 1248;
const int WIN_HEIGHT = 1024;
const int SPRITE_SIZE = 64;
const int WALK_SPEED = 2;

#ifndef HEADER_HPP
        #define HEADER_HPP

using namespace sf;
using namespace std;

void checkBtn();
void animPlayer();
void renderWorld(sf::RenderWindow& window);
sf::Color getTileColor(int state);
//void inputHandler(Event event, RenderWindow &window);
#endif