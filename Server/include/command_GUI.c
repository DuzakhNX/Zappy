#include "./header.h"
#include "./player.h"
#include "./network.h"

void client_gui_message(client_t *sml)
{
    int valread;
    int sd;

    valread = read(sd, sml->read_buffer, 1024);
    sml->read_buffer[valread] = '\0';
    if (valread == 0) {
        } else {
            sml->read_buffer[valread] = '\0';
            condition(sml);
        }
}