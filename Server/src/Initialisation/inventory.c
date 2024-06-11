/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Initialisation des inventaires
*/

#include "../../include/zappy.h"

void initialise_inventory(zappy_t *zappy, inventory_t *inventory)
{
    inventory->food = zappy->map.height * zappy->map.width * 0.5;
    inventory->linemate = zappy->map.height * zappy->map.width * 0.3;
    inventory->deraumere = zappy->map.height * zappy->map.width * 0.15;
    inventory->mendiane = zappy->map.height * zappy->map.width * 0.1;
    inventory->sibur = zappy->map.height * zappy->map.width * 0.1;
    inventory->phiras = zappy->map.height * zappy->map.width * 0.08;
    inventory->thystame = zappy->map.height * zappy->map.width * 0.05;
}
