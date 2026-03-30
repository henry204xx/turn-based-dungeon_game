# Compiler settings
CXX := g++
CXXFLAGS := -std=c++17 -I include -MMD -MP
LDFLAGS := 
BUILD_DIR := bin
TARGET := $(BUILD_DIR)/game

# Source files (automatically discovered)
SRC_DIR := src
SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

# Main targets
all: $(TARGET)

# Link object files
$(TARGET): $(OBJS)
	@mkdir -p $(@D)
	@$(CXX) $(LDFLAGS) $^ -o $@

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(@D)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

# Run target
run: $(TARGET)
	@./$(TARGET)

# Build and then run the project
build: all run

# Clean
clean:
	@rm -rf $(BUILD_DIR)

# Rebuild
rebuild: clean all

# Include dependencies
-include $(DEPS)

.PHONY: all clean rebuild run build
