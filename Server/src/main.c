/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Main du programme
*/

#include "../include/network.h"
#include "../include/zappy.h"

//zappy_server -p port -x width -y height -n name1 name2 ... -c clientsNb -f freq
bool quit = false;

void signal_handler(int sig)
{
    if (sig == SIGINT) {
        printf("\nServer close\n");
        quit = true;
    }
}

int main(int ac, char **av)
{
    zappy_t zappy;
    server_t server = {.addr_serv = {0}};
    
    signal(SIGINT, signal_handler);
    initialise_utils(ac, av, &zappy);
    initialise_connexion(ac, av, &server);
    start_zappy(&zappy, &server);
    for (int i = 0; i != zappy.map.height; i++) {
        for (int j = 0; j != zappy.map.width; j++) {
            printf("bct %d %d %d %d %d %d %d %d %d\n", j, i, zappy.map.tiles[j][i].food,
    zappy.map.tiles[j][i].linemate, zappy.map.tiles[j][i].deraumere, zappy.map.tiles[j][i].sibur, zappy.map.tiles[j][i].mendiane,
    zappy.map.tiles[j][i].phiras, zappy.map.tiles[j][i].thystame);
        }
    }
    return 0;
}
