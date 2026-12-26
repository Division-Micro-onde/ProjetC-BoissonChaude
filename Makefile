CC = gcc
CFLAGS = -Wall -Wextra -Iheaders
BIN_DIR = bin
TARGET = $(BIN_DIR)/ProjetC-BoissonChaude
SOURCES = main.c $(wildcard lib/*.c)
.PHONY: all clean

all: clean
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -c $(SOURCES)
	mv *.o $(BIN_DIR)/
	$(CC) $(BIN_DIR)/*.o -o $(TARGET)
	rm -f $(BIN_DIR)/*.o
	./$(TARGET)

clean:
	rm -rf $(BIN_DIR)
