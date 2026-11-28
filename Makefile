
CC = clang
CFLAGS = -Wall -Wextra -std=c17 -Iinclude

SRC = $(wildcard src/*.c)
TARGET = texty

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
