ifeq ($(OS),Windows_NT)
	EXE ?= dabbaba-150a.exe
else
	EXE ?= dabbaba-150a
endif

CC ?= gcc
CFLAGS ?= -O3
ALL_CFLAGS := $(CFLAGS) -fcommon -Wno-implicit-function-declaration -Wno-implicit-int -Wno-return-type
LDFLAGS := -lm

all: $(EXE)

$(EXE): dabbaba_150a_ja/src/dabbaba.c
	$(CC) $< $(ALL_CFLAGS) $(LDFLAGS) -o $@

clean:
	rm -f $(EXE)

.PHONY: all clean
