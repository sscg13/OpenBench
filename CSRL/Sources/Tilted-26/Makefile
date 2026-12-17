ifeq ($(OS),Windows_NT)
	EXE ?= Tilted-26.exe
else
	EXE ?= Tilted-26
endif

CXX ?= g++
CXXFLAGS ?= -O3 -march=native -std=c++17

all: $(EXE)

$(EXE): STiltedDriverV3.cpp STiltedSearchEvalV3.cpp STiltedMoveGenV4.cpp STiltedEngine.cpp STiltedBase.cpp
	$(CXX) STiltedDriverV3.cpp $(CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
