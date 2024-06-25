/*
** EPITECH PROJECT, 2024
** Epitech YEP Zappy
** File description:
** Commande Look
*/

#include "../../../include/zappy.h"

void first_look(zappy_t *zappy, player_t *player, char **args)
{
    char str[128];

    player->start = clock();
}

void add_message(char *new, char *old)
{
    memmove(new + strlen(new), old, strlen(old) + 1);
}

int player_on_tile(zappy_t *zappy, position_t xy)
{
    player_t *tmp = malloc(sizeof(player_t));
    int total = 0;

    SLIST_FOREACH(tmp, &zappy->head, next) {
        if (tmp->position.x == xy.x && tmp->position.y == xy.y)
            total++;
    }
    return total;
}

void up_sep(player_t *player, look_t coords, int i, int n)
{
    if (i + 1 != coords.l || n + 1 != coords.k) {
        add_message(player->message, ",");
    }
}

void down_sep(player_t *player, look_t coords, int i, int n)
{
    if (i - 1 != coords.l || n - 1 != coords.k) {
        add_message(player->message, ",");
    }
}

void left_sep(player_t *player, look_t coords, int i, int n)
{
    if (i - 1 != coords.k || n + 1 != coords.l) {
        add_message(player->message, ",");
    }
}

void right_sep(player_t *player, look_t coords, int i, int n)
{
    if (i + 1 != coords.k || n - 1 != coords.l) {
        add_message(player->message, ",");
    }
}

void tile_content(player_t *player, zappy_t *zappy, int x, int y)
{
    position_t xy = {x, y};
    inventory_t inv = zappy->map.tiles[xy.y][xy.x];
    int nb_players = player_on_tile(zappy, xy);
    int food = inv.food;
    int linemate = inv.linemate;
    int deraumere = inv.deraumere;
    int sibur = inv.sibur;
    int mendiane = inv.mendiane;
    int phiras = inv.phiras;
    int thystame = inv.thystame;
    int total = 0;

    for (int i = 0; i != nb_players; i++, total++)
        add_message(player->message, " player");
    for (int i = 0; i != food; i++, total++)
        add_message(player->message, " food");
    for (int i = 0; i != linemate; i++, total++)
        add_message(player->message, " linemate");
    for (int i = 0; i != deraumere; i++, total++)
        add_message(player->message, " deraumere");
    for (int i = 0; i != sibur; i++, total++)
        add_message(player->message, " sibur");
    for (int i = 0; i != mendiane; i++, total++)
        add_message(player->message, " mendiane");
    for (int i = 0; i != phiras; i++, total++)
        add_message(player->message, " phiras");
    for (int i = 0; i != thystame; i++, total++)
        add_message(player->message, " thystame");
    if (total == 0)
        add_message(player->message, " ");
}

void correct_posi(int *n, int *goal, int lim)
{
    if (goal == NULL && *n == lim)
        *n = 0;
    else if (goal == NULL && *n < 0)
        *n = lim - 1;
    if (*n == lim) {
        *n = 0;
        *goal -= lim;
    } else if (*n < 0) {
        *n = lim - 1;
        *goal += lim;
    }
}

void look_up(zappy_t *zappy, player_t *player)
{
    look_t position = {1,
    player->position.x,
    player->position.x + 1,
    player->position.y + player->level + 1};

    add_message(player->message, "[");
    for (int i = player->position.y; i != position.l;
    i++, position.i += 2, position.j -= 1) {
        correct_posi(&i, &position.l, zappy->map.height);
        correct_posi(&position.j, NULL, zappy->map.width);
        position.k = position.j + position.i;
        for (int n = position.j; n != position.k; n++) {
            correct_posi(&n, &position.k, zappy->map.width);
            tile_content(player, zappy, n, i);
            up_sep(player, position, i, n);
        }
    }
    add_message(player->message, " ]\n");
}

void look_down(zappy_t *zappy, player_t *player)
{
    look_t position = {1, player->position.x, player->position.x + 1,
    player->position.y - player->level - 1};

    add_message(player->message, "[");
    for (int i = player->position.y; i != position.l; i--,
    position.j += 2, position.j += 1) {
        correct_posi(&i, &position.l, zappy->map.height);
        correct_posi(&position.j, NULL, zappy->map.width);
        position.k = position.j - position.j;
        for (int n = position.j; n != position.k; n--) {
            correct_posi(&n, &position.k, zappy->map.width);
            tile_content(player, zappy, n, i);
            down_sep(player, position, i, n);
        }
    }
    add_message(player->message, " ]\n");
}

void look_right(zappy_t *zappy, player_t *player)
{
    look_t position = {1, player->position.y,
    player->position.x + player->level + 1, player->position.y + 1};

    add_message(player->message, "[");
    for (int i = player->position.x; i != position.k; i++,
    position.i += 2, position.j += 1) {
        correct_posi(&i, &position.k, zappy->map.width);
        correct_posi(&position.j, NULL, zappy->map.height);
        position.l = position.j - position.i;
        for (int n = position.j; n != position.l; n--) {
            correct_posi(&n, &position.l, zappy->map.height);
            tile_content(player, zappy, i, n);
            right_sep(player, position, i, n);
        }
    }
    add_message(player->message, " ]\n");
}

void look_left(zappy_t *zappy, player_t *player)
{
    look_t position = {1, player->position.y,
    player->position.x - player->level - 1, player->position.y + 1};

    add_message(player->message, "[");
    for (int i = player->position.x; i != position.k; i--,
    position.i += 2, position.j -= 1) {
        correct_posi(&i, &position.k, zappy->map.width);
        correct_posi(&position.j, NULL, zappy->map.height);
        position.l = position.j + position.i;
        for (int n = position.j; n != position.l; n++) {
            correct_posi(&n, &position.l, zappy->map.height);
            tile_content(player, zappy, i, n);
            left_sep(player, position, i, n);
        }
    }
    add_message(player->message, " ]\n");
}

void find_players(zappy_t *zappy, position_t tile, char *buffer)
{
    player_t *player;

    SLIST_FOREACH(player, &zappy->head, next) {
        if (player->position.x == tile.x && player->position.y == tile.y) {
            strcat(buffer, "player ");
        }
    }
}

void get_visible_positions(position_t *positions, player_t *player, map_t map)
{
    int index = 0;
    int dx = 0, dy = 0;
    int level = player->level;
    int map_width = map.width;
    int map_height = map.height;
    position_t start = player->position;

    switch (player->mouv) {
        case UP:
            dy = -1;
            break;
        case RIGHT:
            dx = 1;
            break;
        case DOWN:
            dy = 1;
            break;
        case LEFT:
            dx = -1;
            break;
    }
    for (int dist = 0; dist <= level; dist++) {
        for (int i = -dist; i <= dist; i++) {
            int x = (start.x + dx * dist + i * dy + map_width) % map_width;
            int y = (start.y + dy * dist + i * dx + map_height) % map_height;
            positions[index++] = (position_t){x, y};
        }
    }
}

void append_tile_resources(char *buffer, zappy_t *zappy, inventory_t *tile, position_t pos)
{
    char tile_info[256] = "";

    find_players(zappy, pos, buffer);
    for (int i = 0; i < tile->food; i++)
        strcat(tile_info, "food ");
    for (int i = 0; i < tile->linemate; i++)
        strcat(tile_info, "linemate ");
    for (int i = 0; i < tile->deraumere; i++)
        strcat(tile_info, "deraumere ");
    for (int i = 0; i < tile->sibur; i++)
        strcat(tile_info, "sibur ");
    for (int i = 0; i < tile->mendiane; i++)
        strcat(tile_info, "mendiane ");
    for (int i = 0; i < tile->phiras; i++)
        strcat(tile_info, "phiras ");
    for (int i = 0; i < tile->thystame; i++)
        strcat(tile_info, "thystame ");
    if (strlen(tile_info) > 0) {
        tile_info[strlen(tile_info) - 1] = '\0';
        strcat(buffer, tile_info);
        strcat(buffer, ", ");
    }
}

void look(zappy_t *zappy, player_t *player, char **args)
{
    (void)args;
    char buffer[4096] = "[";
    position_t positions[100];
    int level = player->level;
    int map_width = zappy->map.width;
    int map_height = zappy->map.height;
    position_t pos;

    get_visible_positions(positions, player, zappy->map);
    for (int i = 0; i < (level + 1) * (level + 1); i++) {
        pos = positions[i];
        append_tile_resources(buffer, zappy, &zappy->map.tiles[pos.x][pos.y], pos);
    }
    if (strlen(buffer) > 1)
        buffer[strlen(buffer) - 2] = '\0';
    strcat(buffer, "]\n");
    add_message(player->message, buffer);
    return;
}

/*void look(zappy_t *zappy, player_t *player, char **args)
{
    if (player->mouv == UP)
        look_up(zappy, player);
    if (player->mouv == RIGHT)
        look_right(zappy, player);
    if (player->mouv == DOWN)
        look_down(zappy, player);
    if (player->mouv == LEFT)
        look_left(zappy, player);
	}*/
