CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDFLAGS =
TARGET = hash_separate_chaining
SRC = hash_separate_chaining.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
