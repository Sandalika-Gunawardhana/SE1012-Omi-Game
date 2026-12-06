CC = cc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
CPPFLAGS = -Iinclude

MODULES = src/card.c src/player.c src/strategy.c src/file_handler.c src/ui.c src/game.c
HEADERS = $(wildcard include/*.h)
TARGET = omi-game
TEST_TARGET = tests/test_game

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): main.c $(MODULES) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) main.c $(MODULES) -o $@

run: $(TARGET)
	./$(TARGET)

$(TEST_TARGET): tests/test_game.c $(MODULES) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) tests/test_game.c $(MODULES) -o $@

test: $(TEST_TARGET)
	@set -e; work=$$(mktemp -d); trap 'rm -rf "$$work"' EXIT; \
	    cd "$$work"; "$(CURDIR)/$(TEST_TARGET)" > test-output.txt || \
	        { tail -n 60 test-output.txt; exit 1; }; \
	    tail -n 1 test-output.txt

clean:
	rm -f $(TARGET) $(TEST_TARGET) main.o src/*.o
	rm -rf $(TARGET).dSYM $(TEST_TARGET).dSYM
