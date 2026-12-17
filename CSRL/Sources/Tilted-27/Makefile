ifeq ($(OS),Windows_NT)
	EXE ?= Tilted-27.exe
else
	EXE ?= Tilted-27
endif

CXX ?= g++
CXXFLAGS ?= -O3 -march=native
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++17

all: $(EXE)

$(EXE): STiltedDriverV3.cpp STiltedMoveGenV5.cpp STiltedSearchEvalV4.cpp STiltedEngine.h STiltedBitboards.h stiltedposition.h
	$(CXX) STiltedDriverV3.cpp STiltedMoveGenV5.cpp STiltedSearchEvalV4.cpp $(ALL_CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
