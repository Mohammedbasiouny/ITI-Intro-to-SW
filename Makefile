CXX := g++
CXXFLAGS := -std=c++14 -Wall -Wextra -Wpedantic -Isrc
TARGET := atm

SRCS := $(wildcard src/*.cpp src/*/*.cpp)
OBJS := $(SRCS:.cpp=.o)

.PHONY: all clean run test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
ifeq ($(OS),Windows_NT)
	$(TARGET).exe
else
	./$(TARGET)
endif

test:
	@echo "No automated test suite configured yet. See tests/test-cases.md and docs/engineering/testing-strategy.md."

clean:
ifeq ($(OS),Windows_NT)
	del /Q $(subst /,\,$(OBJS)) $(TARGET) $(TARGET).exe 2>NUL || exit 0
else
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
endif
