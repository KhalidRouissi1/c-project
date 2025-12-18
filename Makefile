CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = gestion_apprenants
SOURCE = gestion_apprenants.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
