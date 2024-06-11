/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Structure de gestion de zappy
*/

#pragma once

#include "./network.h"
#include "./player.h"
#include "./map.h"

typedef struct zappy_s {
    int player_id;
    int freq;
    int nb_teams;
    char **teams;
    map_t map;
    SLIST_HEAD(, player_t) head;
    //player_t **players;
    //queue player_t;
    inventory_t inventory;
} zappy_t;
