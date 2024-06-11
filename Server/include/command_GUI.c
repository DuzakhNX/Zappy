#include "./header.h"
#include "./player.h"
#include "./network.h"

void client_gui_message(client_t *sml)
{
    int valread;
    int sd;

    valread = read(sml->sd, sml->buffer, 1024);
    sml->buffer[valread] = '\0';
    if (valread == 0) {
        } else {
            sml->buffer[valread] = '\0';
            condition(sml);
        }
}