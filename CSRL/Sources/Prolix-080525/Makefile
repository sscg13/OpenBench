ifeq ($(OS),Windows_NT)
	EXE ?= Prolix-080525.exe
	ifeq ($(origin CXX),default)
		CXX := g++
	endif
else
	EXE ?= Prolix-080525
	ifneq ($(origin CXX),command line)
		CXX := $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
	endif
endif

EVALFILE ?= shatranj-net30.nnue
ARCH ?= native
SOURCES := src/Prolix.cpp src/uci.cpp src/xboard.cpp src/search.cpp src/datagen/datagen.cpp src/eval/nnue.cpp src/tt.cpp src/history.cpp src/datagen/viriformat.cpp src/board.cpp src/external/Fathom/tbprobe.cpp
CXXFLAGS ?= -O3 -march=$(ARCH)
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++20 -DEUNNfile=\"$(EVALFILE)\"
DEBUGFLAGS := -g -march=$(ARCH) -std=c++20 -DEUNNfile=\"$(EVALFILE)\"

all: $(EXE)

$(EXE): $(SOURCES)
	$(CXX) $^ $(ALL_CXXFLAGS) -o $@

debug: $(SOURCES)
	$(CXX) $^ $(DEBUGFLAGS) -o debug$(if $(filter Windows_NT,$(OS)),.exe,)

clean:
	rm -f $(EXE) debug debug.exe

.PHONY: all debug clean
