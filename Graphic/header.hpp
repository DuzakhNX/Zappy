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
#include <random>
#include <ctime>


const int WIN_WIDTH = 1248;
const int WIN_HEIGHT = 1024;
const int SPRITE_SIZE = 64;
const int WALK_SPEED = 2;
const int TILE_SIZE = 64;

#ifndef HEADER_HPP
        #define HEADER_HPP

using namespace sf;
using namespace std;

void checkBtn();
void animPlayer();
void renderWorld(sf::RenderWindow& window);
//void inputHandler(Event event, RenderWindow &window);
#endif