/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Commande Eject
*/

#include "../../../include/zappy.h"

void first_eject(zappy_t *zappy, player_t *player, char **args)
{
    char str[128];
    player_t *temp = malloc(sizeof(player_t));
    player_t *tmp = malloc(sizeof(player_t));

    player->start = clock();
    sprintf(str, "pex %d\n", player->id);
    add_info_to_gui(zappy, str);
    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (tmp->id != player->id &&
        player->position.x == tmp->position.x &&
        player->position.y == tmp->position.y) {
            temp = tmp;
            change_direction(temp, player->mouv);
            verify_limit(zappy, temp);
        }
    }
}

void eject(zappy_t *zappy, player_t *player, char **args)
{
    player_t *tmp = malloc(sizeof(player_t));
    char ok[8] = "ok\n";

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (tmp->id != player->id &&
            player->position.x == tmp->position.x &&
            player->position.y == tmp->position.y) {
                change_direction(tmp, player->mouv);
                verify_limit(zappy, tmp);
        }
    }
    memmove(player->message + strlen(player->message), ok, strlen(ok) + 1);
}
