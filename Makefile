# Compiler
CXX = g++

# Compiler flags
# -std=c++17 (from your CMake file)
# -Iinclude (from your CMake file)
# -g (for debugging)
# -Wall (to show all warnings)
CXXFLAGS = -std=c++17 -Iinclude -g -Wall

# Project name
TARGET = rekey_sim

# Directories
SRCDIR = src
OBJDIR = obj
BINDIR = bin

# Automatically find all .cpp source files in the src directory
SOURCES = $(wildcard $(SRCDIR)/*.cpp)

# Create a list of object files in the obj/ directory
OBJECTS = $(patsubst $(SRCDIR)/%.cpp,$(OBJDIR)/%.o,$(SOURCES))

# Default rule: build the executable
all: $(TARGET)

# Rule to link the executable
$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)
	@echo "Build complete: $(TARGET)"

# Pattern rule to compile .cpp files into .o files
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	# Ensure the object directory exists
	@mkdir -p $(OBJDIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule to install the executable (from your CMake file)
install: $(TARGET)
	@mkdir -p $(BINDIR)
	mv $(TARGET) $(BINDIR)/
	@echo "Installed $(TARGET) to $(BINDIR)/"

# Rule to clean up build files
clean:
	@echo "Cleaning up..."
	rm -f $(TARGET)
	rm -rf $(OBJDIR)

# Phony targets are rules that don't represent actual files
.PHONY: all clean install