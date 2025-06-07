CXX = g++
CXXFLAGS=-ggdb -std=c++20 -Wall -Wextra -Werror -Wfatal-errors -pedantic

all: clean hw9

hw9: src/dijkstras_main.cpp obj/dijkstras.o
	$(CXX) $(CXXFLAGS) src/dijkstras_main.cpp obj/dijkstras.o -o bin/hw9

obj/dijkstras.o: src/dijkstras.cpp src/dijkstras.h
	$(CXX) $(CXXFLAGS) -c src/dijkstras.cpp -o obj/dijkstras.o

clean:
	rm -f obj/*.o bin/hw9