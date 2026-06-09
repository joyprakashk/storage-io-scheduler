# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

# Directories
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build
BIN_DIR = bin

# Target executable
TARGET = $(BIN_DIR)/scheduler

# Source files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

# Default target
all: directories $(TARGET)

# Create necessary directories
directories:
	@mkdir -p $(BUILD_DIR)
	@mkdir -p $(BIN_DIR)
	@mkdir -p benchmarks

# Link object files
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)
	@echo "Build complete: $(TARGET)"

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the scheduler
run: $(TARGET)
	@./$(TARGET)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "Clean complete"

# Run tests (placeholder for now)
test: directories
	@echo "Compiling test suite..."
	$(CXX) $(CXXFLAGS) tests/test_suite.cpp $(SRC_DIR)/Scheduler.cpp $(SRC_DIR)/FCFS.cpp $(SRC_DIR)/SSTF.cpp $(SRC_DIR)/SCAN.cpp $(SRC_DIR)/CSCAN.cpp $(SRC_DIR)/Utils.cpp -o $(BIN_DIR)/test_suite
	@echo "Running tests..."
	@./$(BIN_DIR)/test_suite

# Show help
help:
	@echo "Storage I/O Scheduler - Build System"
	@echo ""
	@echo "Targets:"
	@echo "  make          - Build the project"
	@echo "  make run      - Build and run scheduler"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make test     - Run test suite"
	@echo "  make help     - Show this message"

.PHONY: all directories run clean test help
