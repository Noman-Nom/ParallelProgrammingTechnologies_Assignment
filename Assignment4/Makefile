CXX = g++
CXXFLAGS = -std=c++17 -fopenmp -O2 -Wall -Wextra

TARGETS = matrix_multiplication matrix_multiplication_test

all: $(TARGETS)

matrix_multiplication: matrix_multiplication.cpp
	$(CXX) $(CXXFLAGS) -o matrix_multiplication matrix_multiplication.cpp

matrix_multiplication_test: matrix_multiplication_test.cpp
	$(CXX) $(CXXFLAGS) -o matrix_multiplication_test matrix_multiplication_test.cpp

run: matrix_multiplication
	./matrix_multiplication

test: matrix_multiplication_test
	./matrix_multiplication_test

clean:
	rm -f $(TARGETS) matrix_results.txt

help:
	@echo "Available targets:"
	@echo "  all        - Compile all programs"
	@echo "  matrix_multiplication  - Compile interactive program"
	@echo "  matrix_multiplication_test - Compile test program"
	@echo "  run        - Compile and run interactive program"
	@echo "  test       - Run test suite"
	@echo "  clean      - Remove executables and results"
	@echo "  help       - Display this help message"

.PHONY: all run test clean help
