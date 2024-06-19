#include <iostream>
#include <cstring>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstdlib>
#include <cstdio>
#include <sys/time.h>
#include <errno.h>

#define MAX_CLIENTS 30
#define BUFFER_SIZE 1024

int main(int argc, char* argv[]) {
    if (argc != 7) {
        std::cerr << "Usage: " << argv[0] << " -p <port> -x <width> -y <height>" << std::endl;
        return 1;
    }

    int port = 0, width = 0, height = 0;

    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "-p" && i + 1 < argc) {
            port = std::stoi(argv[i + 1]);
            ++i;
        } else if (std::string(argv[i]) == "-x" && i + 1 < argc) {
            width = std::stoi(argv[i + 1]);
            ++i;
        } else if (std::string(argv[i]) == "-y" && i + 1 < argc) {
            height = std::stoi(argv[i + 1]);
            ++i;
        }
    }

    if (port == 0 || width == 0 || height == 0) {
        std::cerr << "Invalid port, width, or height" << std::endl;
        return 1;
    }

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
    server_addr.sin_port = htons(port);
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

    printf("Server is listening on port %d\n", port);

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

                    // Check if the received command is "msz\n"
                    if (strcmp(buffer, "msz\n") == 0) {
                        char response[BUFFER_SIZE];
                        snprintf(response, sizeof(response), "msz %d %d\n", width, height);
                        send(i, response, strlen(response), 0);
                    }
                }
            }
        }
    }

    close(server_socket);
    return 0;
}
