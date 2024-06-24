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
            add_command_priority(tmp, &PLAYER_COMMANDS[13], NULL);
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

void incantation_success(zappy_t *zappy, player_t *player)
{
    char str[128];
    char strr[128];
    player_t *tmp = malloc(sizeof(player_t));
    int level = player->level;

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (tmp->position.x == player->position.x &&
            tmp->position.y == player->position.y &&
            tmp->level == level &&
            tmp->statut == VIVANT) {
                tmp->level++;
                sprintf(str, "plv %d %d\n", tmp->id, tmp->level);
                sprintf(strr, "Current level: %d\n", tmp->level);
                memmove(tmp->message + strlen(tmp->message), strr, strlen(strr) + 1);
                add_info_to_gui(zappy, str);
        }
        memset(str, 0, strlen(str));
        memset(strr, 0, strlen(strr));
    }
}

void incantation_fail(zappy_t *zappy, player_t *player)
{
    char str[128];
    char ko[8] = "ko\n";
    player_t *tmp = malloc(sizeof(player_t));

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (tmp->position.x == player->position.x &&
            tmp->position.y == player->position.y &&
            tmp->level == player->level &&
            tmp->statut == VIVANT) {
                sprintf(str, "pie %d %d %d\n", tmp->position.x, tmp->position.y, 0);
                memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
                add_info_to_gui(zappy, str);
        }
    }
}

void incantation(zappy_t *zappy, player_t *player, char **args)
{
    char str[128];
    char strr[128];
    inventory_t *inv = &zappy->map.tiles[player->position.y][player->position.x];
    int x = player->position.x;
    int y = player->position.y;

    if (can_incantate(zappy, player)) {
        use_inv_for_incantation(zappy, inv, player->level);
        sprintf(strr, "bct %d %d %d %d %d %d %d %d %d\n", x, y,
        zappy->map.tiles[y][x].food,
        zappy->map.tiles[y][x].linemate,
        zappy->map.tiles[y][x].deraumere,
        zappy->map.tiles[y][x].sibur,
        zappy->map.tiles[y][x].mendiane,
        zappy->map.tiles[y][x].phiras,
        zappy->map.tiles[y][x].thystame);
        add_info_to_gui(zappy, strr);
        incantation_success(zappy, player);
        sprintf(str, "pie %d %d %d\n", player->position.x, player->position.y, player->level);
        add_info_to_gui(zappy, str);
    } else
        incantation_fail(zappy, player);
}
