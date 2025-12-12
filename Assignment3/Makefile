# Makefile for OpenMP Pi Calculation Assignment 3

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 -fopenmp -O2 -Wall -Wextra

# Target executables
TARGETS = pi_calculation pi_calculation_test

# Default target
all: $(TARGETS)

# Main program
pi_calculation: pi_calculation.cpp
	$(CXX) $(CXXFLAGS) -o pi_calculation pi_calculation.cpp

# Test program
pi_calculation_test: pi_calculation_test.cpp
	$(CXX) $(CXXFLAGS) -o pi_calculation_test pi_calculation_test.cpp

# Run main program
run: pi_calculation
	./pi_calculation

# Run test program
test: pi_calculation_test
	./pi_calculation_test

# Clean build artifacts
clean:
	rm -f $(TARGETS)
	rm -f pi_calculation_results.txt

# Help target
help:
	@echo "Available targets:"
	@echo "  all         - Compile all programs (default)"
	@echo "  pi_calculation - Compile main program"
	@echo "  pi_calculation_test - Compile test program"
	@echo "  run         - Run main program"
	@echo "  test        - Run test program"
	@echo "  clean       - Remove build artifacts"
	@echo "  help        - Show this help message"

.PHONY: all run test clean help
