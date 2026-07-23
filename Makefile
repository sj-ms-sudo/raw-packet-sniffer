CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

SRC = src/main.c \
      src/socket.c \
      src/capture.c \
      src/hex_dump.c \
	  src/ethernet.c

TARGET = build/sniffer

all:
	mkdir -p build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -rf build

run:
	sudo ./build/sniffer