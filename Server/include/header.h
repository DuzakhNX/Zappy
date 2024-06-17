/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Includes
*/

#pragma once

#include <netinet/in.h>
#include <sys/select.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <signal.h>
#include <sys/queue.h>

typedef struct zappy_s zappy_t;
typedef struct inventory_s inventory_t;
typedef struct player_s player_t;
typedef struct position_s position_t;
typedef struct server_s server_t;
typedef struct client_s client_t;
typedef enum inv_s inv_t;

int get_port(int, char **);
int get_width(int, char **);
int get_height(int, char **);
int get_nbclients(int, char **);
int get_freq(int, char**);
void get_teams(int, int, char **, zappy_t *);
void initialise_utils(int, char **, zappy_t *);
void initialise_map(zappy_t *);
void initialise_inventory(zappy_t *, inventory_t *);
void initialise_inventory_map(zappy_t *, inventory_t *);
void initialise_teams(int, char **, zappy_t *);
void initialise_players(int, zappy_t *);
void new_player(player_t *, char *, zappy_t *);
void new_egg(player_t *, char *, zappy_t *, position_t);
void random_position(zappy_t *, position_t *);
int random_mouvement(void);
void start_zappy(zappy_t *, server_t *);
void signal_handler(int);
void generate_ressources(zappy_t *);
void random_ressource(zappy_t *, inv_t);
void add_ressource_to_map(int, int, inventory_t, zappy_t *);
void initialise_connexion(int, char **, server_t *);
void clean_fd_set(fd_set *, server_t *);
void initialise_client(client_t *, struct sockaddr_in, int);
void accept_connexion(fd_set *, server_t *);
void receive_message(zappy_t *, server_t *, fd_set *);
void manage_player(zappy_t *, client_t *, char **);
void player_to_team(zappy_t *, client_t *, char *);
bool is_valid_team_name(zappy_t *, char *);
int get_unsued_player(zappy_t *, char *);
void execute_command(zappy_t *, client_t *, int, char *);
void execute_one_command(zappy_t *, client_t *, char *);
void handle_first_command(zappy_t *, client_t *, char **);
void recup_args(char ***, char *);
bool verify_empty(char *);
bool is_empty(int, client_t *);
void free_array(char ***);
void add_info_to_gui(zappy_t *, char *);
