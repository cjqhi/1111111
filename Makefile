CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

TARGET = tetris
SRC = main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

selftest: $(TARGET)
	./$(TARGET) --selftest

clean:
	rm -f $(TARGET)

.PHONY: all selftest clean
