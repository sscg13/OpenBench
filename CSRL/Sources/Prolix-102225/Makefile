ifeq ($(OS),Windows_NT)
	EXE ?= Prolix-102225.exe
	ifeq ($(origin CXX),default)
		CXX := g++
	endif
	ifeq ($(origin CC),default)
		CC := gcc
	endif
else
	EXE ?= Prolix-102225
	ifneq ($(origin CXX),command line)
		CXX := $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
	endif
	ifneq ($(origin CC),command line)
		CC := $(shell command -v clang >/dev/null 2>&1 && echo clang || echo gcc)
	endif
endif

EVALFILE ?= shatranj-net37.nnue
ARCH ?= native
OBJDIR ?= obj

CPP_SRCS := src/Prolix.cpp src/uci.cpp src/xboard.cpp src/search.cpp src/datagen/datagen.cpp src/eval/nnue.cpp src/tt.cpp src/history.cpp src/datagen/viriformat.cpp src/board.cpp
C_SRCS := src/external/probetool/jtbprobe.c src/external/probetool/jtbinterface_bb.c
CPP_OBJS := $(patsubst %.cpp,$(OBJDIR)/%.o,$(CPP_SRCS))
C_OBJS := $(patsubst %.c,$(OBJDIR)/%.o,$(C_SRCS))
OBJS := $(CPP_OBJS) $(C_OBJS)

CXXFLAGS ?= -O3 -march=$(ARCH)
CFLAGS ?= -O3 -march=$(ARCH)
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++17 -DEUNNfile=\"$(EVALFILE)\"
ALL_CFLAGS := $(CFLAGS)
DEBUGFLAGS := -g -march=$(ARCH) -std=c++17 -DEUNNfile=\"$(EVALFILE)\"

all: $(EXE)

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(ALL_CXXFLAGS) -c $< -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(ALL_CFLAGS) -c $< -o $@

$(EXE): $(OBJS)
	$(CXX) $(ALL_CXXFLAGS) -o $@ $^

debug: $(CPP_SRCS) $(C_SRCS)
	$(CXX) $^ $(DEBUGFLAGS) -o debug$(if $(filter Windows_NT,$(OS)),.exe,)

clean:
	rm -rf $(OBJDIR) $(EXE) debug debug.exe

.PHONY: all debug clean
