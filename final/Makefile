CC = clang
SRC = src/main.c src/game.c src/player.c src/utils.c src/log.c
INCLUDE = include
TARGET = guess_game
LOG = game.log


$(TARGET): $(SRC)
	$(CC) $(SRC) -o $(TARGET) -I $(INCLUDE)

clean:
	rm -f $(TARGET) $(LOG)
