# Omri Sabag
# Mail - gunrhxcd2001@gmail.com

# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -g -std=c++17

# Source and object files
OBJS = main.o Graph.o Node.o Algorithms.o Queue.o Stack.o UnionFind.o
EXEC = main

# Default target
all: $(EXEC)

# Link all object files into final executable
$(EXEC): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(EXEC) $(OBJS)

# Compilation rules
main.o: main.cpp Graph.hpp Algorithms.hpp Queue.hpp Stack.hpp UnionFind.hpp
	$(CXX) $(CXXFLAGS) -c main.cpp

Graph.o: Graph.cpp Graph.hpp Node.hpp
	$(CXX) $(CXXFLAGS) -c Graph.cpp

Node.o: Node.cpp Node.hpp
	$(CXX) $(CXXFLAGS) -c Node.cpp

Algorithms.o: Algorithms.cpp Algorithms.hpp Graph.hpp Queue.hpp Stack.hpp UnionFind.hpp Edge.hpp NodeData.hpp
	$(CXX) $(CXXFLAGS) -c Algorithms.cpp

Queue.o: Queue.cpp Queue.hpp
	$(CXX) $(CXXFLAGS) -c Queue.cpp

Stack.o: Stack.cpp Stack.hpp
	$(CXX) $(CXXFLAGS) -c Stack.cpp

UnionFind.o: UnionFind.cpp UnionFind.hpp
	$(CXX) $(CXXFLAGS) -c UnionFind.cpp

# Run demo
Main: all
	./$(EXEC)

# Run tests
test: test.cpp Graph.cpp Node.cpp Algorithms.cpp Queue.cpp Stack.cpp UnionFind.cpp
	$(CXX) $(CXXFLAGS) test.cpp Graph.cpp Node.cpp Algorithms.cpp Queue.cpp Stack.cpp UnionFind.cpp -o test
	./test

# Check for memory leaks
valgrind: all
	valgrind --leak-check=full ./$(EXEC)

# Clean up build files
clean:
	rm -f *.o $(EXEC) test
