CXX ?= g++
CXXFLAGS ?= -O2
override CXXFLAGS += -std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wconversion

.PHONY: all run test sanitize leakcheck clean

all: matrix

matrix: main.o matrix.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test_matrix: tests/test_matrix.o matrix.o
	$(CXX) $(CXXFLAGS) $^ -o $@

%.o: %.cpp matrix.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: matrix
	./matrix

test: test_matrix
	./test_matrix

# Runs the tests with checks for memory errors and undefined behavior
sanitize:
	$(CXX) $(CXXFLAGS) -g -fsanitize=address,undefined -fno-sanitize-recover=all tests/test_matrix.cpp matrix.cpp -o test_sanitize
	./test_sanitize

# Needs Valgrind, which is available on Linux
leakcheck: test_matrix
	valgrind --leak-check=full --error-exitcode=1 ./test_matrix

clean:
	rm -f *.o tests/*.o matrix test_matrix test_sanitize
