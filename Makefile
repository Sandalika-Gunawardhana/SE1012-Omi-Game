CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests
TARGET = omi-game
TEST_TARGET = tests/test_game

SOURCES = $(SRC_DIR)/card.c $(SRC_DIR)/player.c $(SRC_DIR)/strategy.c \
          $(SRC_DIR)/file_handler.c $(SRC_DIR)/ui.c $(SRC_DIR)/game.c main.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $^ -o $@

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

main.o: main.c
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_DIR)/test_game.c $(SRC_DIR)/card.c $(SRC_DIR)/player.c \
                  $(SRC_DIR)/strategy.c $(SRC_DIR)/file_handler.c \
                  $(SRC_DIR)/game.c $(SRC_DIR)/ui.c
	$(CC) $(CFLAGS) -I$(INCLUDE_DIR) $^ -o $@

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(OBJECTS) partner_cards.txt game_log.txt
