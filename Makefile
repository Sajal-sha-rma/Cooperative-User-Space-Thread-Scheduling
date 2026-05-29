CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -g

SRC    := runtime.cpp main.cpp
OBJ    := $(SRC:.cpp=.o)
TARGET := scheduler

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp runtime.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
