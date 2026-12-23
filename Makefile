# Compiler
CXX = g++

# Compiler Flags
CXXFLAGS = -Wall -Wextra -g

# Target Execuatable
TARGET = main

# Source Files
SRCS = $(wildcard src/*.cpp)

# Object Files
OBJS = $(SRCS:.cpp=.o)

# Rule for Linking Object Files to Executables
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Default Rule for Compilation
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Rule for Build/Run Executable
all: $(TARGET) run

# Rule to Run Executable
run: $(TARGET)
	$(TARGET)

# Clean Rule
clean:
	rm -f $(TARGET) $(OBJS)