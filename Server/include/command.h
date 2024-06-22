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
    void (*second_function)(zappy_t *, player_t *, char **);
    char **args;
    int exec_time;
} command_t;

static command_t PLAYER_COMMANDS[] = {
    {"Forward", NULL, NULL, NULL, 0},
    {"Right", NULL, NULL, NULL, 0},
    {"Left", NULL, NULL, NULL, 0},
    {"Look", NULL, NULL, NULL, 0},
    {"Inventory", NULL, NULL, NULL, 0},
    {"Broadcast", NULL, NULL, NULL, 0},
    {"Connect_nbr", NULL, NULL, NULL, 0},
    {"Fork", NULL, NULL, NULL, 0},
    {"Eject", NULL, NULL, NULL, 0},
    {"Take", NULL, NULL, NULL, 0},
    {"Set", NULL, NULL, NULL, 0},
    {"Incantation", NULL, NULL, NULL, 0},
    {NULL, NULL, NULL, NULL, 0}
};

static command_t GUI_COMMANDS[] = {
    {"msz", msz, NULL, NULL, 0},
    {"bct", bct, NULL, NULL, 0},
    {"mct", mct, NULL, NULL, 0},
    {"tna", tna, NULL, NULL, 0},
    {"ppo", ppo, NULL, NULL, 0},
    {"plv", plv, NULL, NULL, 0},
    {"pin", pin, NULL, NULL, 0},
    {"sgt", sgt, NULL, NULL, 0},
    {NULL, NULL, NULL, NULL, 0}
};
