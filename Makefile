CXX      ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -g -O0

ifeq ($(OS),Windows_NT)
  EXE := .exe
else
  EXE :=
endif

SRC  := ecu.cpp
DEPS := ecu.hpp mini_test.hpp

.PHONY: all run solution run-solution clean

all: tests$(EXE)

tests$(EXE): tests.cpp $(SRC) $(DEPS)
	$(CXX) $(CXXFLAGS) tests.cpp $(SRC) -o $@

tests_solution$(EXE): tests_solution.cpp $(SRC) $(DEPS)
	$(CXX) $(CXXFLAGS) tests_solution.cpp $(SRC) -o $@

run: tests$(EXE)
	./tests$(EXE)

solution: tests_solution$(EXE)

run-solution: tests_solution$(EXE)
	./tests_solution$(EXE)

clean:
	-rm -f tests tests.exe tests_solution tests_solution.exe
