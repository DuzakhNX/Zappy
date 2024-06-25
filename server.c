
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
