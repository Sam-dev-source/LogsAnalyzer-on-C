CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = Logs
SRC = Logs.c

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

asan: $(SRC)
	$(CC) $(CFLAGS) -fsanitize=address -o $(TARGET) $(SRC)

clean:
	rm -f /* ??? */

.PHONY: asan clean