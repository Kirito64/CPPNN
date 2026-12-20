SOURCES = $(wildcard *.cpp)
HEADERS = $(wildcard *.hpp)
OBJ = $(SOURCES:.cpp=.o)
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

MAIN = main

run: $(MAIN)
	./$(MAIN)

$(MAIN): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ -lm

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f *.o $(MAIN)

.PHONY: run clean
