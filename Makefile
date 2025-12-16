CC = clang
CFLAGS = -std=c11 -Wall -Wextra -O2 -g `pkg-config --cflags sdl2`
LDFLAGS = `pkg-config --libs sdl2` -lm

# Source files
SRCS = main.c lexer.c expr.c variables.c interpreter.c graphics.c memory.c audio.c
OBJS = $(SRCS:.c=.o)

# Target executable
TARGET = ataribasic

# Test executables
TEST_LEXER = test_lexer
TEST_EXPR = test_expr
TEST_VARS = test_variables
TEST_INTERP = test_interpreter

.PHONY: all clean test tests

all: $(TARGET)

# Build main executable
$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

# Build object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Build and run tests
test: tests
	@echo "\n=== Running Tests ===\n"
	@./$(TEST_LEXER)
	@./$(TEST_EXPR)
	@./$(TEST_VARS)
	@./$(TEST_INTERP)

tests: $(TEST_LEXER) $(TEST_EXPR) $(TEST_VARS) $(TEST_INTERP)

# Test executables
$(TEST_LEXER): tests/test_lexer.c lexer.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_EXPR): tests/test_expr.c expr.o lexer.o variables.o memory.o audio.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_VARS): tests/test_variables.c variables.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(TEST_INTERP): tests/test_interpreter.c interpreter.o expr.o lexer.o variables.o graphics.o memory.o audio.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Clean build artifacts
clean:
	rm -f $(OBJS) $(TARGET) $(TEST_LEXER) $(TEST_EXPR) $(TEST_VARS) $(TEST_INTERP) *.o

# Install dependencies (for reference)
install-deps:
	brew install sdl2
