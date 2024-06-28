##
## EPITECH PROJECT, 2024
## Epitech YEP Zappy
## File description:
## Makefile de génération du binaire zappy_server
##

SRC	=	./src/ClientManagement/accept_connexion.c	\
		./src/ClientManagement/add_info_to_gui.c	\
		./src/ClientManagement/assign_command.c		\
		./src/ClientManagement/manage_player.c		\
		./src/ClientManagement/receive_message.c	\
		./src/ClientManagement/write.c				\
		./src/CommandManagement/AI/broadcast.c		\
		./src/CommandManagement/AI/forward.c		\
		./src/CommandManagement/AI/inventory.c		\
		./src/CommandManagement/AI/left.c			\
		./src/CommandManagement/AI/look.c			\
		./src/CommandManagement/AI/look_sep.c		\
		./src/CommandManagement/AI/look_dir.c		\
		./src/CommandManagement/AI/move.c			\
		./src/CommandManagement/AI/right.c			\
		./src/CommandManagement/AI/fork.c			\
		./src/CommandManagement/AI/connect.c		\
		./src/CommandManagement/AI/hatching.c		\
		./src/CommandManagement/AI/eject.c			\
		./src/CommandManagement/AI/inventory_tool.c	\
		./src/CommandManagement/AI/set.c			\
		./src/CommandManagement/AI/take.c			\
		./src/CommandManagement/AI/incantation.c	\
		./src/CommandManagement/AI/incantation_next.c\
		./src/CommandManagement/GUI/bct.c			\
		./src/CommandManagement/GUI/mct.c			\
		./src/CommandManagement/GUI/msz.c			\
		./src/CommandManagement/GUI/pin.c			\
		./src/CommandManagement/GUI/plv.c			\
		./src/CommandManagement/GUI/ppo.c			\
		./src/CommandManagement/GUI/sgt.c			\
		./src/CommandManagement/GUI/tna.c			\
		./src/CommandManagement/add_new_command.c	\
		./src/CommandManagement/command_management.c\
		./src/Initialisation/client.c				\
		./src/Initialisation/connexion.c			\
		./src/Initialisation/inventory.c			\
		./src/Initialisation/map.c					\
		./src/Initialisation/player.c				\
		./src/Initialisation/zappy.c				\
		./src/PlayerManagement/disconnect.c			\
		./src/PlayerManagement/execute_command.c	\
		./src/PlayerManagement/new_player.c			\
		./src/PlayerManagement/player_death.c		\
		./src/Tools/args_initialiser.c				\
		./src/Tools/args_next.c						\
		./src/Tools/args_nextt.c					\
		./src/Tools/args_nexttt.c					\
		./src/generate_ressource.c					\
		./src/main.c								\
		./src/start_zappy.c

NAME	=	../zappy_server

all:
	gcc -o $(NAME) $(SRC)

clean:
	rm -f *~

fclean:	clean
	rm -f $(NAME)

re:	fclean all
