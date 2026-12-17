ifeq ($(OS),Windows_NT)
	EXE ?= Prolix-020224.exe
	CXX ?= g++
else
	EXE ?= Prolix-020224
	CXX ?= $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
endif

CXXFLAGS ?= -O3 -march=native
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++23

all: $(EXE)

$(EXE): Engine.cpp
	$(CXX) $< $(ALL_CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
