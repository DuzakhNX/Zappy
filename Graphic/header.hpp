/*
** EPITECH PROJECT, 2023
** C++game1_Udemy
** File description:
** header.hpp
*/

#ifndef HEADER_HPP
        #define HEADER_HPP
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/Network.hpp>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <utility>
#include <random>
#include <ctime>
#include <cstring>


const int WIN_WIDTH = 1248;
const int WIN_HEIGHT = 1024;
const int SPRITE_SIZE = 64;
const int WALK_SPEED = 2;
const int TILE_SIZE = 64;


using namespace sf;
using namespace std;

void checkBtn();
void animPlayer();
int gui_server();
void draw_map(sf::RenderWindow& window);
void renderWorld(sf::RenderWindow& window, const std::vector<std::vector<std::string>>& map,
int mapWidth, int mapHeight);
void playVideo(sf::RenderWindow& window);
void displayLoading(sf::RenderWindow& window);
#endif