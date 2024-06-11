/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Création d'un nouveau joueur
*/

#include "../../include/zappy.h"

void new_player(player_t *new, char *name, zappy_t *zappy)
{
    new->team_name = name;
    new->id = zappy->player_id;
    new->level = 1;
    new->statut = NONE;
    strcpy(new->message, "");
    new->direction = random_direction();
    random_position(zappy, &(new->position));
    initialise_inventory(zappy, &(new->inventory));
}
