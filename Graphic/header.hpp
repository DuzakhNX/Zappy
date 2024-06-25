/*
** EPITECH PROJECT, 2024
** zappy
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


const int WIN_WIDTH = 1920;
const int WIN_HEIGHT = 1080;
const int SPRITE_SIZE = 64;
const int WALK_SPEED = 2;


using namespace sf;
using namespace std;

typedef struct {
    int food;
    int linemate;
    int deraumere;
    int sibur;
    int mendiane;
    int phiras;
    int thystame;
} Resources;

typedef struct {
    int id;
    int x;
    int y;
    int orientation;
    int level;
    Resources inventory;
    std::string teamName;
    sf::Sprite sprite;
} PlayerData;

typedef struct {
    std::vector<std::string> teamNames;
} TeamData;


typedef struct {
    Resources resources;
} TileData;

typedef struct {
    int width;
    int height;
    std::vector<std::vector<TileData>> tiles;
} mapdata_t;

void fillScreenWithSprite(sf::RenderWindow *window);
int gui_server(const std::string&, unsigned short ,  mapdata_t *map);
void parse_tna_message(const std::string& message, TeamData* teamData);
void displayResources(sf::RenderWindow *window, const Resources& resources);
void parse_plv_message(const std::string& message, std::vector<PlayerData>& players);
void parse_ppo_message(const std::string& message, std::vector<PlayerData>& players);
void update_player_orientation(PlayerData& player, int newOrientation, int x, int y);
void parse_pin_message(const std::string& command, std::vector<PlayerData>& players);
#endif