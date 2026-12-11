CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -O2 -Iinclude

SRCS := src/main.cpp src/Terminal.cpp src/Input.cpp src/Buffer.cpp src/Renderer.cpp
OBJS := $(SRCS:.cpp=.o)
TARGET := kikoo

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJS)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)