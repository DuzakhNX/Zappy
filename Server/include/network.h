/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Structure de gestion des inventaires
*/

#pragma once

#include "./header.h"
#include "./player.h"

typedef struct client_s {
    struct sockaddr_in addr;
    int fd;
    bool disconnect;
    char write_buffer[8];
    char read_buffer[4096];
    player_t *player;
    SLIST_ENTRY(client_t) next;
} client_t;

typedef struct server_s {
    int port;
    int sockfd;
    struct sockaddr_in addr_serv;
    socklen_t size;
    client_t *server_client;
} server_t;
