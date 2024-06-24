/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Commande take
*/

#include "../../../include/zappy.h"

void first_take(zappy_t *zappy, player_t *player, char **args)
{
    char str[128];
    char ko[8] = "ko\n";
    inventory_t *all = &zappy->map.tiles[player->position.y][player->position.x];
    inv_t inv = get_inventory(args[1]);

    if (inv == NONE) {
        memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
        player->start = -2;
        return;
    }
    if (!remain_inv(*all, inv, 1)) {
        memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
        player->start = -2;
        return;
    }
    player->start = clock();
    sprintf(str, "pgt %d %d\n", player->id, inv);
    add_info_to_gui(zappy, str);
}

void take(zappy_t *zappy, player_t *player, char **args)
{
    char ok[8] = "ok\n";
    char ko[8] = "ko\n";
    inventory_t *all = &zappy->map.tiles[player->position.y][player->position.x];
    inv_t inv = get_inventory(args[1]);

    if (inv == NONE) {
        memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
        return;
    } else if (!remain_inv(*all, inv, 1)) {
        memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
        return;
    }
    collect_inv(all, inv, 1);
    collect_inv(&zappy->inventory, inv, 1);
    drop_inv(&player->inventory, inv, 1);
    memmove(player->message + strlen(player->message), ok, strlen(ok) + 1);
    update_inv(zappy, player, *all);
}
