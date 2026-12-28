ifeq ($(OS),Windows_NT)
	EXE ?= Prolix-010225.exe
	ifeq ($(origin CXX),default)
		CXX := g++
	endif
else
	EXE ?= Prolix-010225
	ifneq ($(origin CXX),command line)
		CXX := $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
	endif
endif

EVALFILE ?= shatranj-net14.nnue
SOURCES := Prolix.cpp external/Fathom/tbprobe.cpp
CXXFLAGS ?= -O3 -march=native
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++20 -DEUNNfile=\"$(EVALFILE)\"

all: $(EXE)

$(EXE): $(SOURCES)
	$(CXX) $^ $(ALL_CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
