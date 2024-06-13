#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <sys/types.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024
#define DRAW_MAP_INTERVAL 1

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int bytes_received;

    while ((bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("Received: %s\n", buffer);

        send(client_socket, buffer, bytes_received, 0);
    }

    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    fd_set master_set, read_fds;
    int fdmax;
    struct timeval tv, last_draw_time, current_time;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Socket binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("Socket listening failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    FD_ZERO(&master_set);
    FD_SET(server_socket, &master_set);
    fdmax = server_socket;

    gettimeofday(&last_draw_time, NULL);

    while (1) {
        read_fds = master_set;
        tv.tv_sec = 1;
        tv.tv_usec = 0;

        int activity = select(fdmax + 1, &read_fds, NULL, NULL, &tv);
        if (activity == -1) {
            perror("select");
            exit(EXIT_FAILURE);
        }

        gettimeofday(&current_time, NULL);
        if ((current_time.tv_sec - last_draw_time.tv_sec) >= DRAW_MAP_INTERVAL) {
            for (int i = 0; i <= fdmax; i++) {
                if (FD_ISSET(i, &master_set) && i != server_socket) {
                    char *message = "draw map";
                    send(i, message, strlen(message), 0);
                }
            }
            gettimeofday(&last_draw_time, NULL);
        }

        if (FD_ISSET(server_socket, &read_fds)) {
            client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
            if (client_socket == -1) {
                perror("accept");
            } else {
                FD_SET(client_socket, &master_set);
                if (client_socket > fdmax) {
                    fdmax = client_socket;
                }
                printf("Client connected\n");
            }
        }

        for (int i = 0; i <= fdmax; i++) {
            if (FD_ISSET(i, &read_fds) && i != server_socket) {
                char buffer[BUFFER_SIZE];
                int bytes_received = recv(i, buffer, sizeof(buffer), 0);
                if (bytes_received <= 0) {
                    if (bytes_received == 0) {
                        printf("Client disconnected\n");
                    } else {
                        perror("recv");
                    }
                    close(i);
                    FD_CLR(i, &master_set);
                } else {
                    buffer[bytes_received] = '\0';
                    printf("Received: %s\n", buffer);
                }
            }
        }
    }

    close(server_socket);
    return 0;
}
