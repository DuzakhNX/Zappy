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
        }
    if (strncasecmp(sml->read_buffer, "msz\n", 4) == 0) {
        write(sd, "msz X Y\n", strlen("msz X Y\n"));
        return;
    }
    if (strncasecmp(sml->read_buffer, "bct X Y\n", 8) == 0) {
        write(sd, "bct X Y q0 q1 q2 q3 q4 q5 q6\n", strlen("bct X Y q0 q1 q2 q3 q4 q5 q6\n"));
        return;
    }
    if (strncasecmp(sml->read_buffer, "mct\n ", 4) == 0) {
        write(sd, "bct X Y q0 q1 q2 q3 q4 q5 q6\n * nbr_tiles", strlen("bct X Y q0 q1 q2 q3 q4 q5 q6\n * nbr_tiles"));
        return;
    }
    if (strncasecmp(sml->read_buffer, "tna\n", 4) == 0) {
        write(sd, "tna N\n * nbr_teams", strlen("tna N\n * nbr_teams"));
        return;
    }
    if (strncasecmp(sml->read_buffer, "ppo #n\n", 7) == 0) {
        write(sd, "ppo #n X Y O\n", strlen("ppo #n X Y O\n"));
        return;
    }
    if (strncasecmp(sml->read_buffer, "plv #n\n ", 7) == 0) {
        write(sd, "plv #n L\n", strlen("plv #n L\n"));
        return;
    }
    if (strncasecmp(sml->read_buffer, "pin #n\n", 7) == 0) {
        write(sd, "pin #n\n", strlen("pin #n\n"));
        return;
    }

     if (strncasecmp(sml->read_buffer, "sgt\n", 4) == 0) {
        write(sd, "sgt\n", strlen("sgt\n"));
        return;
    }
     if (strncasecmp(sml->read_buffer, "pin #n\n", 7) == 0) {
        write(sd, "pin #n\n", strlen("pin #n\n"));
        return;
    }
     if (strncasecmp(sml->read_buffer, "pin #n\n", 7) == 0) {
        write(sd, "pin #n\n", strlen("pin #n\n"));
        return;
    }

}