CC := gcc
CFLAGS := -Wall -Wextra -Werror -std=c11
LDFLAGS := -lncurses

BUILD_DIR := build
TARGET := $(BUILD_DIR)/game_of_life
SRC := src/game_of_life.c

.PHONY: all run clean rebuild

all: $(TARGET)

$(TARGET): $(SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET) templates/Gun.txt

clean:
	rm -rf $(BUILD_DIR)

rebuild: clean all
