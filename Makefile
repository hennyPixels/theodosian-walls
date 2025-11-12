# Makefile for Theodosian Walls simulation
# Requires GCC with C23 (C2x) support

CC = gcc
CFLAGS = -std=c2x -Wall -Wextra -O2 -g
LDFLAGS = -lm
TARGET = theodosian
SOURCE = theodosian_walls_game.c

# Build the executable
all: $(TARGET)

$(TARGET): $(SOURCE)
	@echo "Compiling Theodosian Walls simulation..."
	$(CC) $(CFLAGS) $(SOURCE) $(LDFLAGS) -o $(TARGET)
	@echo "Build complete! Run with: ./$(TARGET)"

# Build with debug symbols
debug: CFLAGS += -DDEBUG -O0
debug: clean $(TARGET)

# Build with maximum optimization
release: CFLAGS = -std=c2x -Wall -Wextra -O3 -DNDEBUG
release: clean $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	@echo "Cleaning..."
	rm -f $(TARGET) *.o *~ core

# Display file statistics
stats:
	@echo "=== Code Statistics ==="
	@echo "Lines of code:"
	@wc -l $(SOURCE)
	@echo ""
	@echo "Comments:"
	@grep -c "^[[:space:]]*//\|^[[:space:]]*/\*" $(SOURCE) || true
	@echo ""
	@echo "Functions:"
	@grep -c "^[a-zA-Z_].*(.*).*{" $(SOURCE) || true
	@echo ""
	@echo "Structures:"
	@grep -c "^typedef struct" $(SOURCE) || true

# Check for common issues
check: $(SOURCE)
	@echo "Running static analysis..."
	$(CC) $(CFLAGS) -fsyntax-only $(SOURCE)
	@echo "Syntax check passed!"

# Format code (requires clang-format)
format:
	@if command -v clang-format >/dev/null 2>&1; then \
		echo "Formatting code..."; \
		clang-format -i $(SOURCE); \
		echo "Formatting complete!"; \
	else \
		echo "clang-format not found. Install with: sudo apt-get install clang-format"; \
	fi

# Generate assembly output (for learning)
assembly: $(SOURCE)
	$(CC) $(CFLAGS) -S $(SOURCE) -o $(TARGET).s
	@echo "Assembly generated: $(TARGET).s"

# Generate preprocessor output (for learning)
preprocess: $(SOURCE)
	$(CC) $(CFLAGS) -E $(SOURCE) -o $(TARGET).i
	@echo "Preprocessed output: $(TARGET).i"

# Help target
help:
	@echo "Theodosian Walls - Makefile Commands"
	@echo "===================================="
	@echo "make          - Build the program"
	@echo "make debug    - Build with debug symbols"
	@echo "make release  - Build optimized release"
	@echo "make run      - Build and run the program"
	@echo "make clean    - Remove build artifacts"
	@echo "make stats    - Show code statistics"
	@echo "make check    - Run syntax check"
	@echo "make format   - Format code (requires clang-format)"
	@echo "make assembly - Generate assembly output"
	@echo "make preprocess - Generate preprocessor output"
	@echo "make help     - Show this help"

.PHONY: all debug release run clean stats check format assembly preprocess help
