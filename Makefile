CC = gcc
CFLAGS = -Wall -Wextra -Iheaders

BIN_DIR = bin
TARGET = $(BIN_DIR)/boisson
SOURCES = main.c $(wildcard lib/*.c)
OBJECTS = $(addprefix $(BIN_DIR)/,$(notdir $(SOURCES:.c=.o)))

VPATH = lib
HEADERS = $(wildcard headers/*.h)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

$(BIN_DIR)/%.o: %.c $(HEADERS) | $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -f $(BIN_DIR)/*.o $(TARGET)