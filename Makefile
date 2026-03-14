CXX      = clang++
CXXFLAGS = -std=c++17 -Wall -O2
LDFLAGS  = -lraylib -framework OpenGL -framework OpenAL -framework Cocoa -framework IOKit

RAYLIB_FLAGS := $(shell pkg-config --cflags --libs raylib 2>/dev/null)
ifneq ($(RAYLIB_FLAGS),)
    CXXFLAGS += $(shell pkg-config --cflags raylib)
    LDFLAGS  = $(shell pkg-config --libs raylib)
endif

OBJS = main.o CS3113/cs3113.o CS3113/Entity.o

TARGET = lunar_lander

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

main.o: main.cpp CS3113/Entity.h CS3113/cs3113.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

CS3113/cs3113.o: CS3113/cs3113.c CS3113/cs3113.h
	$(CXX) $(CXXFLAGS) -c CS3113/cs3113.c -o CS3113/cs3113.o

CS3113/Entity.o: CS3113/Entity.cpp CS3113/Entity.h CS3113/cs3113.h
	$(CXX) $(CXXFLAGS) -c CS3113/Entity.cpp -o CS3113/Entity.o

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
