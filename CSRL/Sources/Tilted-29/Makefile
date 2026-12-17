ifeq ($(OS),Windows_NT)
	EXE ?= Tilted-29.exe
else
	EXE ?= Tilted-29
endif

CXX ?= g++
CXXFLAGS ?= -O3 -march=native -std=c++17

all: $(EXE)

$(EXE): STiltedDriverV3.cpp STiltedMoveGenV5.cpp STiltedSearchEvalV4.cpp STiltedEngine.h STiltedBitboards.h STiltedPosition.h
	$(CXX) STiltedDriverV3.cpp STiltedMoveGenV5.cpp STiltedSearchEvalV4.cpp $(CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
