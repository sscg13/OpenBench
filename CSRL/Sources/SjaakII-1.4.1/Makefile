ifeq ($(OS),Windows_NT)
	EXE ?= SjaakII-1.4.1.exe
	CLOCK_DEF :=
	LDFLAGS := -lm
else
	EXE ?= SjaakII-1.4.1
	CLOCK_DEF := -DHAVE_CLOCK_GETTIME
	LDFLAGS := -lm -lrt
endif

CC ?= gcc
CXX ?= g++
OBJDIR ?= obj
CFLAGS ?= -O3 -msse4.2
CXXFLAGS ?= -O3 -msse4.2
ALL_CFLAGS := $(CFLAGS) -DSJAAKIIVERSION=\"1.4.1\" -DDATADIR=\"./\" $(CLOCK_DEF) -Iinclude
ALL_CXXFLAGS := $(CXXFLAGS) -DSJAAKIIVERSION=\"1.4.1\" -DDATADIR=\"./\" -Iinclude

C_SRCS := src/misc/ansi.c src/misc/aligned_malloc.c src/misc/cfgpath.c src/misc/genrand.c src/misc/keypressed.c src/misc/snprintf.c src/misc/softexp.c src/hash/hashkey.c src/hash/hashtable.c src/hash/evalhash.c src/timer/timer.c
CC_SRCS := src/eval/pst.cc src/rules/game.cc src/rules/move.cc src/rules/san.cc src/rules/squares.cc src/xboard.cc
OBJS := $(addprefix $(OBJDIR)/,$(notdir $(C_SRCS:.c=.o) $(CC_SRCS:.cc=.o)))

vpath %.c src/misc src/hash src/timer
vpath %.cc src/eval src/rules src

all: $(EXE)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) $(ALL_CFLAGS) -c $< -o $@

$(OBJDIR)/%.o: %.cc | $(OBJDIR)
	$(CXX) $(ALL_CXXFLAGS) -c $< -o $@

$(EXE): $(OBJS)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

clean:
	rm -rf $(OBJDIR) $(EXE)

.PHONY: all clean
