CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g

main:main.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

.PHONY: clean
clean:
	rm -f main
