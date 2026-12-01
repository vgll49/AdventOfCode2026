CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -O2 -Iinclude

DAY ?= 01

TARGET = bin/day$(DAY)
SOURCE = src/day$(DAY).cpp
HEADERS = include/utils.h

all: $(TARGET)

$(TARGET): $(SOURCE) $(HEADERS)
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $(SOURCE) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -rf bin

.PHONY: all run clean