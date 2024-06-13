/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Boucle principale de zappy
*/

#include "../include/zappy.h"

void clean_fd_set(fd_set *set, server_t *server)
{
    client_t *tmp = malloc(sizeof(client_t));
    FD_ZERO(set);
    FD_SET(server->sockfd, set);
    SLIST_FOREACH(tmp, &server->head, next) {
        if (tmp->fd = 0) {
            FD_SET(tmp->fd, set);
        }
    }
}

void start_zappy(zappy_t *zappy, server_t *server)
{
    fd_set readfds;
    fd_set writefds;

    while (quit != true) {
        clean_fd_set(&readfds, server);
        clean_fd_set(&writefds, server);
        select(FD_SETSIZE, &readfds, &writefds, NULL, NULL);
        if (quit == true)
            break;
        accept_connexion(&readfds, server);
        // manage_client_msg(&readfds, zappy, server);
        // exec_command(zappy);
        // write_buffer(server, &writefds);
        //disconnect_clients(&server, zappy);
    }
}
