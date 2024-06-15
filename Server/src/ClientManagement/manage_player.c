/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Fonction d'attributoin des joueurs aux différents clients
*/

#include "../../include/zappy.h"

int get_unsued_player(zappy_t *zappy, char *name)
{
    int i = 0;
    player_t *tmp = malloc(sizeof(player_t));

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (strcmp(tmp->team_name, name) == 0 && tmp->statut == INEXISTANT)
            i++;
    }
    return i;
}

bool is_valid_team_name(zappy_t *zappy, char *team_name)
{
    for (int i = 0; i < zappy->nb_teams; i++) {
        if (strcmp(zappy->teams[i], team_name) == 0)
            return true;
    }
    return false;
}

void player_to_team(zappy_t *zappy, client_t *client, char *name)
{
    char buffer[128];
    char str[128] = "";
    player_t *tmp = malloc(sizeof(player_t));

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (strcmp(tmp->team_name, name) == 0 && tmp->statut == INEXISTANT) {
            tmp->statut = VIVANT;
            client->player = tmp;
            sprintf(buffer, "%d\n%d %d\n",
            get_unsued_player(zappy, name),
            zappy->map.width, zappy->map.height);
            memmove(client->player->message + strlen(client->player->message), buffer, strlen(buffer) + 1);
            sprintf(str, "pns %d %d\n", client->player->id, VIVANT);
            add_info_to_gui(zappy, str);
            break;
        }
    }
}

void manage_player(zappy_t *zappy, client_t *client, char **args)
{
    char str[128] = "ko\n";
    if (is_valid_team_name(zappy, args[0])) {
        player_to_team(zappy, client, args[0]);
    } else {
        memmove(client->write_buffer + strlen(client->write_buffer), str, strlen(str) + 1);
    }
}
