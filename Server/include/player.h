/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Structure de représentation des joueurs
*/

#pragma once

#include "./header.h"
#include "./inventory.h"

typedef struct position_s {
    int x;
    int y;
} position_t;

typedef enum direction_s {
    UP_CENTER,
    UP_LEFT,
    CENTER_LEFT,
    DOWN_LEFT,
    DOWN_CENTER,
    DOWN_RIGHT,
    CENTER_RIGHT,
    UP_RIGHT,
    NONE
} direction_t;

typedef enum mouvement_s {
    UP,
    RIGHT,
    DOWN,
    LEFT
} mouvement_t;

typedef enum statut_s {
    NONE,
    OEUF,
    VIVANT,
    MORT
} statut_t;

typedef struct player_s {
    int id;
    int level;
    char *team_name;
    statut_t statut;
    inventory_t inventory;
    position_t position;
    mouvement_t mouv;
    char message[4096];
    SLIST_ENTRY(player_t) next;
} player_t;
