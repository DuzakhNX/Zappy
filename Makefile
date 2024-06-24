##
## EPITECH PROJECT, 2024
## ZAPPY
## File description:
## Originel Makefile
##

SERVER	=	./Server

AI	=	./zappy_ai

GUI	=	./Graphic

SERVER_BIN	=	zappy_server

AI_BIN	=	zappy_ai

GUI_BIN	=	zappy_gui

all:	$(SERVER_BIN) $(AI_BIN) $(GUI_BIN)

$(SERVER_BIN):
	make -C $(SERVER)

$(AI_BIN):
	make -C	$(AI)

$(GUI_BIN):
	make -C	$(GUI)

clean_server:
	make clean -C $(SERVER)

clean_ai:
	make clean -C $(AI)

clean_gui:
	make clean -C $(GUI)

fclean_server:
	make fclean -C $(SERVER)

fclean_ai:
	make fclean -C $(AI)

fclean_gui:
	make fclean -C $(GUI)

clean:	clean_server clean_ai clean_gui

fclean:	fclean_server fclean_ai fclean_gui

re:     fclean all

.PHONY: all clean fclean re
