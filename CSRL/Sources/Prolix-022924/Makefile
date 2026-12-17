EXE := Prolix-022924
EVALFILE := shatranj-net2.nnue

SOURCES := Engine.cpp

CXX := clang++

CXXFLAGS := -O3 -march=native -std=c++23 -DEUNNfile=\"$(EVALFILE)\"

SUFFIX := .exe

OUT := $(EXE)$(SUFFIX)


$(EXE): $(SOURCES)
	$(CXX) $^ $(CXXFLAGS) -o $(OUT)
