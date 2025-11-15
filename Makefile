CXX = g++-12
CXXFLAGS = -O2 -std=c++23 -Werror -Wall -Wextra -pedantic

all: main

main: main.cpp sort.h tester.h xoshiro.h generator.h
	$(CXX) $(CXXFLAGS) -o main main.cpp

run: main
	./main

.PHONY: all run
