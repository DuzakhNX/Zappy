##
## EPITECH PROJECT, 2024
## Epitech YEP Zappy
## File description:
## Makefile de génération du binaire zappy_server
##

SRC	=	./src/ClientManagement/accept_connexion.c	\
		./src/ClientManagement/add_info_to_gui.c	\
		./src/ClientManagement/execute_command.c	\
		./src/ClientManagement/manage_player.c		\
		./src/ClientManagement/receive_message.c	\
		./src/Initialisation/client.c				\
		./src/Initialisation/connexion.c			\
		./src/Initialisation/inventory.c			\
		./src/Initialisation/map.c					\
		./src/Initialisation/player.c				\
		./src/Initialisation/zappy.c				\
		./src/PlayerManagement/new_player.c			\
		./src/Tools/args_initialiser.c				\
		./src/generate_ressource.c					\
		./src/main.c								\
		./src/start_zappy.c

NAME	=	zappy_server

all:
	gcc -o $(NAME) $(SRC)

clean:
	rm -f *~

fclean:	clean
	rm -f $(NAME)

re:	fclean all
