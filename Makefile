# ─────────────────────────────────────────────────────────────────────────────
#  Makefile — Dynamic Transit Routing Simulator
#  Requires g++ >= 9 (or any C++17-compliant compiler).
# ─────────────────────────────────────────────────────────────────────────────

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra
TARGET   := transit_sim
SRCS     := main.cpp TransitGraph.cpp

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(TARGET) $(TARGET).exe
