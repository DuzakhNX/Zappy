/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Structure de gestion des commandes
*/

#pragma once
#include "./header.h"

typedef struct zappy_s zappy_t;
typedef struct inventory_s inventory_t;
typedef struct player_s player_t;
typedef struct position_s position_t;
typedef struct server_s server_t;
typedef struct client_s client_t;
typedef struct command_s command_t;
typedef struct look_s look_t;
typedef enum inv_s inv_t;

typedef struct look_s {
    int i;
    int j;
    int k;
    int l;
} look_t;

typedef struct command_s {
    char *cmd;
    void (*function)(zappy_t *, player_t *, char **);
    char **args;
} command_t;

static command_t PLAYER_COMMANDS[] = {
    {"Forward", NULL, NULL},
    {"Right", NULL, NULL},
    {"Left", NULL, NULL},
    {"Look", NULL, NULL},
    {"Inventory", NULL, NULL},
    {"Broadcast", NULL, NULL},
    {"Connect_nbr", NULL, NULL},
    {"Fork", NULL, NULL},
    {"Eject", NULL, NULL},
    {"Take", NULL, NULL},
    {"Set", NULL, NULL},
    {"Incantation", NULL, NULL},
    {NULL, NULL, NULL}
};

static command_t GUI_COMMANDS[] = {
    {"msz", msz, NULL},
    {"bct", bct, NULL},
    {"mct", mct, NULL},
    {"tna", tna, NULL},
    {"ppo", ppo, NULL},
    {"plv", plv, NULL},
    {"pin", pin, NULL},
    {"sgt", sgt, NULL},
    {NULL, NULL, NULL}
};
