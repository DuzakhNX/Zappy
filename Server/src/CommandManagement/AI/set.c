/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Commande Set
*/

#include "../../../include/zappy.h"

void first_set(zappy_t *zappy, player_t *player, char **args)
{
    char str[128];
    char ko[8] = "ko\n";
    inv_t inv = get_inventory(args[1]);

    if (inv == NONE) {
        memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
        player->start = -2;
        return;
    }
    if (!remain_inv(player->inventory, inv, 1)) {
        memmove(player->message + strlen(player->message), ko, strlen(ko) + 1);
        player->start = -2;
        return;
    }
    player->start = clock();
    sprintf(str, "pdr %d %d\n", player->id, inv);
    add_info_to_gui(zappy, str);
}

void set(zappy_t *zappy, player_t *pl, char **args)
{
    char ko[8] = "ko\n";
    char ok[8] = "ok\n";
    inventory_t *all = &zappy->map.tiles[pl->position.y][pl->position.x];
    inv_t inv = get_inventory(args[1]);

    if (inv == NONE) {
        memmove(pl->message + strlen(pl->message), ko, strlen(ko) + 1);
        return;
    }
    if (!remain_inv(pl->inventory, inv, 1)) {
        memmove(pl->message + strlen(pl->message), ko, strlen(ko) + 1);
        return;
    }
    collect_inv(&pl->inventory, inv, 1);
    drop_inv(all, inv, 1);
    drop_inv(&(zappy->inventory), inv, 1);
    memmove(pl->message + strlen(pl->message), ok, strlen(ok) + 1);
    update_inv(zappy, pl, *all);
}
