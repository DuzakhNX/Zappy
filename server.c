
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
