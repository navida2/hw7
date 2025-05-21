CXX = g++
CXXFLAGS=-ggdb -std=c++20 -Wall -Wextra -Werror -Wfatal-errors -pedantic

all:clean hw7

hw7:src/main.cpp obj/sorter.o
	$(CXX) $(CXXFLAGS) src/main.cpp obj/sorter.o -o bin/hw7

obj/sorter.o: src/sorter.cpp src/sorter.h
	$(CXX) $(CXXFLAGS) -c src/sorter.cpp -o obj/sorter.o

clean:
	rm -f obj/*.o bin/hw7