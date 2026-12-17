ifeq ($(OS),Windows_NT)
	EXE ?= Tilted-25.exe
else
	EXE ?= Tilted-25
endif

CXX ?= g++
CXXFLAGS ?= -O3 -march=native -std=c++17

all: $(EXE)

$(EXE): STiltedDriverV2.cpp STiltedSearchEvalV2.cpp STiltedMoveGenV3.cpp
	$(CXX) STiltedDriverV2.cpp $(CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
