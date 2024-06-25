SOURCE = main.py

BINARY = ../zappy_ai

all: $(BINARY)

$(BINARY): $(SOURCE)

		cp $(SOURCE) $(BINARY)
		chmod 777 $(BINARY)

clean:
		rm -f $(BINARY)

fclean: all clean
