
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = build/vehicle_protection.exe

SOURCE = src/main.c src/vehicle.c src/storage.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	@if not exist build mkdir build
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

run: all
	.\$(TARGET)

clean:
	@if exist build rmdir /s /q build

.PHONY: all run clean
