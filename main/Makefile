# Compiler and flags
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2
LDFLAGS  :=
LDLIBS   :=

# Project
TARGET   := telemetry-reception
SRCS     := telemetry-reception.cpp
OBJS     := $(SRCS:.cpp=.o)
DEPS     := $(OBJS:.o=.d)

.PHONY: all clean run debug

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $^ -o $@ $(LDLIBS)

# -MMD -MP: auto-generate header dependencies (rebuild if env.hpp or F1_25.hpp changes)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: $(TARGET)
	./$(TARGET)

# Debug build: make debug
debug: CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g -O0
debug: clean $(TARGET)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

-include $(DEPS)