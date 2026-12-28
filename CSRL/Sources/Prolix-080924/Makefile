ifeq ($(OS),Windows_NT)
	EXE ?= Prolix-080924.exe
	ifeq ($(origin CXX),default)
		CXX := g++
	endif
else
	EXE ?= Prolix-080924
	ifneq ($(origin CXX),command line)
		CXX := $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
	endif
endif

EVALFILE ?= shatranj-net8.nnue
SOURCES := Prolix.cpp
CXXFLAGS ?= -O3 -march=native
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++20 -DEUNNfile=\"$(EVALFILE)\"

all: $(EXE)

$(EXE): $(SOURCES)
	$(CXX) $^ $(ALL_CXXFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
