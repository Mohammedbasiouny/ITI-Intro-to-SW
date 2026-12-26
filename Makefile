CXX := g++
CXXFLAGS := -std=c++14 -Wall -Wextra -Wpedantic -Isrc
TARGET := atm

SRCS := $(wildcard src/*.cpp src/*/*.cpp)
OBJS := $(SRCS:.cpp=.o)

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test:
	@echo "No automated test suite configured yet. See tests/test-cases.md and docs/engineering/testing-strategy.md."

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
