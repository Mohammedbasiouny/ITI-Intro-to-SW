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
ifeq ($(OS),Windows_NT)
	$(if $(shell where rm.exe 2>NUL),rm -f $(OBJS) $(TARGET) $(TARGET).exe,cmd /C "del /Q $(subst /,\,$(OBJS)) $(TARGET) $(TARGET).exe 2>NUL & exit /b 0")
else
	rm -f $(OBJS) $(TARGET) $(TARGET).exe
endif
