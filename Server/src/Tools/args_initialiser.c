/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Fonctions de récupération des arguments
*/

#include "../../include/zappy.h"

int get_port(int ac, char **av)
{
    int port = 0;
    int i = 0;

    for (; i != ac; i++)
        if (strcmp(av[i], "-p") == 0)
            break;
    if (i == ac)
        exit(84);
    if (i + 1 >= ac || atoi(av[i + 1]) <= 0)
        exit(84);
    port = atoi(av[i + 1]);
    return port;
}

int get_width(int ac, char **av)
{
    int y = 0;
    int i = 0;

    for (; i != ac; i++)
        if (strcmp(av[i], "-x") == 0)
            break;
    if (i == ac)
        exit(84);
    if (i + 1 >= ac || atoi(av[i + 1]) <= 0)
        exit(84);
    y = atoi(av[i + 1]);
    return y;
}

int get_height(int ac, char **av)
{
    int x = 10;
    int i = 0;

    for (; i != ac; i++)
        if (strcmp(av[i], "-y") == 0)
            break;
    if (i == ac)
        exit(84);
    if (i + 1 >= ac || atoi(av[i + 1]) <= 0)
        exit(84);
    x = atoi(av[i + 1]);
    return x;
}

int get_nbclients(int ac, char **av)
{
    int nb = 0;
    int i = 0;

    for (; i != ac; i++)
        if (strcmp(av[i], "-c") == 0)
            break;
    if (i == ac)
        exit(84);
    if (i + 1 >= ac || atoi(av[i + 1]) <= 0)
        exit(84);
    nb = atoi(av[i + 1]);
    return nb;
}

int get_freq(int ac, char **av)
{
    int freq = 0;
    int i = 0;

    for (; i != ac; i++)
        if (strcmp(av[i], "-f") == 0)
            break;
    if (i == ac)
        exit(84);
    if (i + 1 >= ac || atoi(av[i + 1]) <= 0)
        exit(84);
    freq = atoi(av[i + 1]);
    return freq;
}

void get_teams(int i, int ac, char **av, zappy_t *zappy)
{
    for (i = i + 1; i < ac && av[i] && av[i][0] != '-'; i++)
    {
        zappy->teams = realloc(zappy->teams, sizeof(char *) * (zappy->nb_teams + 1));
        zappy->teams[zappy->nb_teams] = strdup(av[i]);
        zappy->nb_teams++;
    }
}

size_t count_args(char **args)
{
    size_t i = 0;

    if (args == NULL)
        return i;
    for (; args[i]; i++);
    return i;
}

void random_position(zappy_t *zappy, position_t *position)
{
    position->x = rand() % zappy->map.width;
    position->y = rand() % zappy->map.height;
}

int random_mouvement(void)
{
    mouvement_t direction = RIGHT;
    direction = rand() % 4;
    return direction;
}

void free_array(char ***largs)
{
    char **args = *largs;

    for (size_t i = 0; args[i]; i++) {
        free(args[i]);
    }
    free(*largs);
}

bool is_empty(int val, client_t *client)
{
    if (val == 0)
    {
        client->disconnected = true;
        return true;
    }
    return false;
}

bool verify_empty(char *str)
{
    bool empty = true;
    for (size_t i = 0; str[i]; i++)
    {
        if (str[i] != ' ')
        {
            empty = false;
            return empty;
        }
    }
    return empty;
}

void recup_args(char ***args, char *command)
{
    char *separator = " ";
    char *token = strtok(command, separator);
    char **array = malloc(sizeof(char *));

    array[0] = NULL;
    for (int i = 0; token != NULL; i++)
    {
        array = realloc(array, sizeof(char *) * (i + 2));
        if (array == NULL)
            exit(84);
        array[i] = strdup(token);
        array[i + 1] = NULL;
        token = strtok(NULL, separator);
    }
    *args = array;
}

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

const char *inventaire[] = {
    "food",
    "linemate",
    "deraumere",
    "sibur",
    "mendiane",
    "phiras",
    "thystame",
    NULL
};

inv_t get_inventory(char *inv)
{
    size_t i = 0;

    if (!inv)
        return NONE;
    for (; inventaire[i]; i++) {
        if (strcmp(inventaire[i], inv) == 0)
            break;
    }
    return i;
}

int player_in_tile(zappy_t *zappy, position_t pos, int lvl)
{
    int i = 0;
    player_t *tmp = malloc(sizeof(player_t));

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (tmp->position.x == pos.x &&
            tmp->position.y == pos.y &&
            tmp->level == lvl)
            i++;
    }
    return i;
}
