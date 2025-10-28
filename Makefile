CC = gcc
CFLAGS = -Wall -std=c11
TARGET = playlist

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

clean:
	rm -f $(TARGET)
