ifeq ($(OS),Windows_NT)
	EXE ?= Tilted-21.exe
else
	EXE ?= Tilted-21
endif

CXX ?= g++
CXXFLAGS ?= -O3 -march=native
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++17

all: $(EXE)

$(EXE): STiltedDriver.cpp STiltedSearchEval.cpp STiltedMoveGen.cpp
	$(CXX) STiltedDriver.cpp $(ALL_CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
