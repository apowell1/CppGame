# Cross-platform build for the Flatulan console game.
# The original project shipped only as an Xcode project; this Makefile lets the
# game build and run on Linux (and any system with a C++17 compiler).

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -O2
SRCDIR    = Flatulan_Game
BUILDDIR  = build
BIN       = $(BUILDDIR)/flatulan

# Compile every translation unit in the source directory. GlobalsAndUtilities.h
# is a header (and unused), so it is intentionally excluded.
SRCS = $(wildcard $(SRCDIR)/*.cpp)
OBJS = $(patsubst $(SRCDIR)/%.cpp,$(BUILDDIR)/%.o,$(SRCS))

.PHONY: all run clean

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

$(BUILDDIR)/%.o: $(SRCDIR)/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

run: $(BIN)
	./$(BIN)

clean:
	rm -rf $(BUILDDIR)
