# Makefile for ConfigManager Utility
# Compatible with Linux, macOS, and Windows (with MinGW/MSYS2)

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = test_config
SOURCES = ConfigManager.cpp test_config.cpp
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build the test program
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files to object files
%.o: %.cpp ConfigManager.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe

# Run the test program
run: $(TARGET)
	./$(TARGET)

# Windows-specific target
windows:
	$(CXX) $(CXXFLAGS) -o $(TARGET).exe $(SOURCES)

# Phony targets
.PHONY: all clean run windows

