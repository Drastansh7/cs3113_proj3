CXX = clang++
CXXFLAGS = -std=c++17 -Wall -O2

# use pkg-config if raylib is installed (brew install raylib)
RAYLIB := $(shell pkg-config --cflags --libs raylib 2>/dev/null)
ifneq ($(RAYLIB),)
    CXXFLAGS += $(shell pkg-config --cflags raylib)
    LIBS = $(shell pkg-config --libs raylib)
else
    LIBS = -lraylib -framework OpenGL -framework OpenAL -framework Cocoa -framework IOKit
endif

lunar_lander: main.o CS3113/cs3113.o CS3113/Entity.o
	$(CXX) $^ -o $@ $(LIBS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

CS3113/cs3113.o: CS3113/cs3113.c
	$(CXX) $(CXXFLAGS) -c CS3113/cs3113.c -o CS3113/cs3113.o

CS3113/Entity.o: CS3113/Entity.cpp
	$(CXX) $(CXXFLAGS) -c CS3113/Entity.cpp -o CS3113/Entity.o

clean:
	rm -f main.o CS3113/cs3113.o CS3113/Entity.o lunar_lander
