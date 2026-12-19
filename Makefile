
# C Compiler
CC = gcc

# C++ Compiler for GoogleTest
CXX = g++

# C Compiler flags
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2 -Iinclude

# C++ Compiler flags
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17 -O2 -Iinclude -Iexternal/gtest-install/include

# GoogleTest paths
GTEST_LIB = external/gtest-install/lib

# Application executable
TARGET = build/vehicle_protection.exe

# GoogleTest executable
TEST_TARGET = build/vehicle_tests.exe

# Existing C source files
SOURCE = src/main.c src/vehicle.c src/storage.c

# C files required by unit tests
TEST_SOURCE = src/vehicle.c src/storage.c

# Default target
all: $(TARGET)

# Build main application (existing functionality)
$(TARGET): $(SOURCE)
	@if not exist build mkdir build
	$(CC) $(CFLAGS) $(SOURCE) -o $(TARGET)

# Run application
run: all
	.\$(TARGET)

# Build and link GoogleTest
$(TEST_TARGET): tests/vehicle_test.cpp $(TEST_SOURCE) include/vehicle.h include/storage.h
	@if not exist build mkdir build
	$(CC) $(CFLAGS) -c src/vehicle.c -o build/vehicle.o
	$(CC) $(CFLAGS) -c src/storage.c -o build/storage.o
	$(CXX) $(CXXFLAGS) tests/vehicle_test.cpp build/vehicle.o build/storage.o -L$(GTEST_LIB) -lgtest_main -lgtest -o $(TEST_TARGET)

# Run GoogleTest cases
test: $(TEST_TARGET)
	.\$(TEST_TARGET)

# Clean generated build files
clean:
	@if exist build rmdir /s /q build

.PHONY: all run test clean
