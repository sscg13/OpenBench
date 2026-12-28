ifeq ($(OS),Windows_NT)
	EXE ?= Prolix-040825.exe
	ifeq ($(origin CXX),default)
		CXX := g++
	endif
else
	EXE ?= Prolix-040825
	ifneq ($(origin CXX),command line)
		CXX := $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
	endif
endif

EVALFILE ?= shatranj-net21.nnue
SOURCES := Prolix.cpp uci.cpp xboard.cpp search.cpp nnue.cpp tt.cpp history.cpp viriformat.cpp board.cpp external/Fathom/tbprobe.cpp
CXXFLAGS ?= -O3 -march=native
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++20 -DEUNNfile=\"$(EVALFILE)\"
DEBUGFLAGS := -g -march=native -std=c++20 -DEUNNfile=\"$(EVALFILE)\"

all: $(EXE)

$(EXE): $(SOURCES)
	$(CXX) $^ $(ALL_CXXFLAGS) -o $@

debug: $(SOURCES)
	$(CXX) $^ $(DEBUGFLAGS) -o debug$(if $(filter Windows_NT,$(OS)),.exe,)

clean:
	rm -f $(EXE) debug debug.exe

.PHONY: all debug clean
