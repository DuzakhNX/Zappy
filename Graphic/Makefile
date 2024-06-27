##
## EPITECH PROJECT, 2022
## Makefile
## File description:
## Makefile
##

SRC	=	exemple.cpp	\
		input.cpp	\
		gui_main.cpp	\
		tiles.cpp	\
		send_commands.cpp	\
		parse_commands.cpp	\
		draw_map.cpp	\
		broadcast.cpp

CPPFLAGS = -std=c++20 -Wall -Wextra -Werror

OBJ	=	$(SRC:.cpp=.o)

NAME	=	zappy_gui

all:	$(NAME)

$(NAME):	$(OBJ)
	g++ $(CPPFLAGS) -o $(NAME) $(OBJ) -lsfml-graphics -lsfml-window -lsfml-system -lsfml-network
clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)
	rm -f *~
	rm -f *#
	rm -f unit_tests
	rm -f *.gcda
	rm -f *.gcno
	find . -name "*.o" -type f -delete

re:	fclean	all
