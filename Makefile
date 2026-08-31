CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter

.PHONY: all test clean

all: build/assembler-linker build/simulator

build/assembler-linker: src/assembler_linker.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

build/simulator: src/simulator.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	bash tests/run_tests.sh

clean:
	rm -rf build
