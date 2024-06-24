/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Commande Incantation
*/

#include "../../../include/zappy.h"

void freeze_incantation(zappy_t *zappy, player_t *player, char **args)
{
}

bool can_incantate(zappy_t *zappy, player_t *player)
{
    inventory_t all = zappy->map.tiles[player->position.y][player->position.x];
    int player_nb = player_required[player->level - 1];
    int linemate_nb = linemate_required[player->level - 1];
    int deraumere_nb = deraumere_required[player->level - 1];
    int sibur_nb = sibur_required[player->level - 1];
    int mendiane_nb = mendiane_required[player->level - 1];
    int phiras_nb = phiras_required[player->level - 1];
    int thystame_nb = thystame_required[player->level - 1];

    if (remain_inv(all, LINEMATE, linemate_nb) &&
        remain_inv(all, DERAUMERE, deraumere_nb) &&
        remain_inv(all, SIBUR, sibur_nb) &&
        remain_inv(all, MENDIANE, mendiane_nb) &&
        remain_inv(all, PHIRAS, phiras_nb) &&
        remain_inv(all, THYSTAME, thystame_nb) &&
        player_in_tile(zappy, player->position, player->level) >= player_nb) {
        return true;
    } else
        return false;
}

void start_all_player_incantation(zappy_t *zappy, player_t *player)
{
    char str[128];
    char ele[128] = "Elevation underway\n";
    player_t *tmp = malloc(sizeof(player_t));

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (tmp->id != player->id && tmp->level == player->level && tmp->position.x == player->position.x && tmp->position.y == player->position.y && tmp->statut == VIVANT && tmp->start == -1) {
            memmove(player->message + strlen(player->message), ele, strlen(ele) + 1);
            add_command_priority(&tmp, &PLAYER_COMMANDS[13], NULL);
            tmp->start = clock();
            sprintf(str, " %d", tmp->id);
            add_info_to_gui(zappy, str);
        }
    }
    add_info_to_gui(zappy, "\n");
}

void first_incantation(zappy_t *zappy, player_t *player, char **args)
{
    (void)args;
    char ele[128] = "Elevation underway\n";
    char ko[8] = "ko\n";
    char str[128];

    if (can_incantate(zappy, player)) {
        player->start = clock();
        memmove(player->message + strlen(player->message), ele, strlen(ele) + 1);
        sprintf(str, "pic %d %d %d %d", player->position.x, player->position.y, player->level, player->id);
        add_info_to_gui(zappy, str);
        start_all_player_incantation(zappy, player);
    } else {
        memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
        player->start = -2;
    }
}

void incantation(zappy_t *zappy, player_t *player, char **args)
{
    
}
