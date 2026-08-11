CXX := g++

CPPFLAGS := -MMD -MP
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g

TARGET := app

SOURCES := main.cpp frame.cpp input.cpp globals.cpp objects.cpp
OBJECTS := $(SOURCES:.cpp=.o)
DEPS := $(OBJECTS:.o=.d)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJECTS) $(DEPS)