/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Structure de gestion de la map
*/

#pragma once

#include "./header.h"
#include "./inventory.h"

typedef struct map_s {
    int width;
    int height;
    inventory_t **tiles;
    //player_t **players;
} map_t;
