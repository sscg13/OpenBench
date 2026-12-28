ifeq ($(OS),Windows_NT)
	EXE ?= Prolix-010426.exe
	ifeq ($(origin CXX),default)
		CXX := g++
	endif
	ifeq ($(origin CC),default)
		CC := gcc
	endif
else
	EXE ?= Prolix-010426
	ifneq ($(origin CXX),command line)
		CXX := $(shell command -v clang++ >/dev/null 2>&1 && echo clang++ || echo g++)
	endif
	ifneq ($(origin CC),command line)
		CC := $(shell command -v clang >/dev/null 2>&1 && echo clang || echo gcc)
	endif
endif

EVALFILE ?= shatranj-net47.nnue
ARCH ?= native
TUNE ?= native
OBJDIR ?= obj

rwildcard = $(foreach d,$(wildcard $(1:=/*)),$(call rwildcard,$d,$2) $(filter $(subst *,%,$2),$d))

C_SRCS := $(call rwildcard,src,*.c)
CPP_SRCS := $(call rwildcard,src,*.cpp)

CPP_OBJS := $(patsubst %.cpp,$(OBJDIR)/%.o,$(CPP_SRCS))
C_OBJS := $(patsubst %.c,$(OBJDIR)/%.o,$(C_SRCS))
OBJS := $(CPP_OBJS) $(C_OBJS)

CXXFLAGS ?= -O3 -march=$(ARCH) -mtune=$(TUNE)
CFLAGS ?= -O3 -march=$(ARCH) -mtune=$(TUNE)
ALL_CXXFLAGS := $(CXXFLAGS) -std=c++17 -DEUNNfile=\"$(EVALFILE)\"
DEBUGFLAGS := -g -march=$(ARCH) -mtune=$(TUNE) -std=c++17 -DEUNNfile=\"$(EVALFILE)\"

all: $(EXE)

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(ALL_CXXFLAGS) -c $< -o $@

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(EXE): $(OBJS)
	$(CXX) $(ALL_CXXFLAGS) -o $@ $^
	@echo "Build complete. Run with ./$(EXE)"

debug: $(CPP_SRCS) $(C_SRCS)
	$(CXX) $^ $(DEBUGFLAGS) -o debug$(if $(filter Windows_NT,$(OS)),.exe,)

clean:
	rm -rf $(OBJDIR) $(EXE) debug debug.exe

.PHONY: all debug clean
