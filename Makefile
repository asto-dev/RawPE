CC      = gcc
CFLAGS  = -Wall -Wextra -Iinclude
LDFLAGS = 

SRC_DIR = src
BIN_DIR = bin

SRC = $(SRC_DIR)/main.c $(SRC_DIR)/utils.c
OBJ = $(BIN_DIR)/RawPE

all: $(BIN_DIR) $(OBJ)

$(OBJ): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OBJ) $(LDFLAGS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BIN_DIR)/*

run: all
	./$(OBJ)
