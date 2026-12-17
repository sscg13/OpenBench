ifeq ($(OS),Windows_NT)
	EXE ?= Sjaak-524.exe
else
	EXE ?= Sjaak-524
endif

CC ?= gcc
OBJDIR ?= obj
CFLAGS ?= -O3 -msse4.2
ALL_CFLAGS := $(CFLAGS) -std=gnu99 -DSVNVERSION=\"524\" -Iinclude
LDFLAGS := -lm

C_SRCS := src/computer/computer.c src/eval/evaluate.c src/eval/eval_table.c src/eval/eval_params.c src/eval/pawn_table.c src/eval/see.c src/hash/hashtable.c src/hash/hashkey.c src/misc/genrand.c src/misc/keypressed.c src/misc/softexp.c src/rules/attack_table.c src/rules/bitboard.c src/rules/board.c src/rules/game.c src/rules/large_bitboard.c src/rules/move.c src/rules/movegen.c src/rules/square.c src/search/alphabeta.c src/timer/timer.c src/xboard.c src/variants.c
OBJS := $(addprefix $(OBJDIR)/,$(notdir $(C_SRCS:.c=.o)))

vpath %.c src src/computer src/eval src/hash src/misc src/rules src/search src/timer

all: $(EXE)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(CC) $(ALL_CFLAGS) -c $< -o $@

$(EXE): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

clean:
	rm -rf $(OBJDIR) $(EXE)

.PHONY: all clean
