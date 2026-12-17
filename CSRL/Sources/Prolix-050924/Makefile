EXE := Prolix-050924
EVALFILE := shatranj-net6.nnue

SOURCES := Prolix.cpp

CXX := clang++

CXXFLAGS := -O3 -march=native -DEUNNfile=\"$(EVALFILE)\"

SUFFIX := .exe

OUT := $(EXE)$(SUFFIX)


$(EXE): $(SOURCES)
	$(CXX) $^ $(CXXFLAGS) -o $(OUT)
