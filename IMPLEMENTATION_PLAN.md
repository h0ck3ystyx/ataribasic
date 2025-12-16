# Atari BASIC Interpreter - Implementation Plan

## Project Overview
Build a modern Atari BASIC interpreter for macOS that can execute classic Atari BASIC programs with full graphics and sound support using SDL2.

## Architecture

### Core Components

1. **Lexer/Tokenizer** (`lexer.c`, `lexer.h`)
   - Tokenizes BASIC source code into tokens (keywords, numbers, strings, operators, identifiers)
   - Handles line numbers
   - Recognizes Atari BASIC keywords (GRAPHICS, SOUND, PLOT, etc.)

2. **Parser** (`parser.c`, `parser.h`)
   - Parses tokens into an executable representation
   - Stores program lines in a sorted structure (by line number)
   - Handles immediate mode vs program mode

3. **Interpreter/Executor** (`interpreter.c`, `interpreter.h`)
   - Executes parsed BASIC commands
   - Manages program counter and call stack (for GOSUB/RETURN)
   - Implements control flow (GOTO, FOR/NEXT, IF/THEN)

4. **Variable Storage** (`variables.c`, `variables.h`)
   - Hash table or dynamic array for numeric variables
   - Separate storage for string variables
   - Array support (DIM command)

5. **Expression Evaluator** (`expr.c`, `expr.h`)
   - Recursive descent or shunting-yard algorithm
   - Handles operators: +, -, *, /, ^, MOD
   - Comparison operators: =, <, >, <=, >=, <>
   - Built-in functions: ATN, COS, SIN, SQR, INT, ABS, etc.

6. **Graphics System** (`graphics.c`, `graphics.h`)
   - SDL2 wrapper for Atari graphics modes
   - Implements GRAPHICS 0-11 modes (text and bitmap)
   - GTIA modes 9-11 support
   - Pixel plotting, line drawing, color management
   - Text rendering in graphics modes

7. **Sound System** (`sound.c`, `sound.h`)
   - SDL2 audio for 4-voice sound
   - POKEY chip emulation (distortion, pitch, volume)
   - Audio buffer management

8. **Memory System** (`memory.c`, `memory.h`)
   - POKE/PEEK implementation
   - Special memory locations (708-712 for colors, 82/83 for margins, 752 for cursor, etc.)
   - Shadow registers for Atari compatibility

9. **I/O System** (`io.c`, `io.h`)
   - PRINT, INPUT commands
   - PRINT #6 for screen positioning
   - File I/O (if implementing OPEN, CLOSE, etc.)

10. **Main Entry Point** (`main.c`)
    - Command-line argument parsing
    - File loading
    - REPL mode if no file specified
    - SDL2 initialization and cleanup

## Test-Driven Development Approach

### Testing Strategy

1. **Unit Tests** (`tests/` directory)
   - Each component has its own test file
   - Test files: `test_lexer.c`, `test_parser.c`, `test_expr.c`, etc.
   - Use a simple testing framework (custom or minimal library)

2. **Integration Tests**
   - Test complete BASIC programs
   - Store sample programs in `samples/` directory
   - Validate expected output

3. **TDD Workflow**
   - Write test first (RED)
   - Implement minimal code to pass test (GREEN)
   - Refactor for clarity and performance (REFACTOR)
   - Repeat

### Test Framework
Create a simple testing framework in `tests/test_framework.h`:
```c
#define ASSERT_EQ(a, b) if ((a) != (b)) { printf("FAIL: %s:%d\n", __FILE__, __LINE__); return 1; }
#define ASSERT_STR_EQ(a, b) if (strcmp(a, b) != 0) { printf("FAIL: %s:%d\n", __FILE__, __LINE__); return 1; }
#define RUN_TEST(test) if (test() != 0) { failed++; } total++;
```

## Implementation Phases

### Phase 1: Foundation (TDD)
**Goal**: Basic interpreter without graphics/sound

1. **Setup**
   - Create Makefile
   - Set up directory structure
   - Install SDL2 (via Homebrew)

2. **Lexer Implementation**
   - Write tests for tokenizing numbers, keywords, operators
   - Implement lexer
   - Test: "10 PRINT 42" → tokens: [LINE_NUM(10), PRINT, NUMBER(42)]

3. **Parser Implementation**
   - Write tests for parsing simple statements
   - Implement parser for PRINT, LET, GOTO
   - Test: Parse "10 PRINT 42" into executable structure

4. **Variable Storage**
   - Write tests for storing/retrieving variables
   - Implement hash table or dynamic array
   - Test: SET("A", 10), GET("A") → 10

5. **Expression Evaluator**
   - Write tests for arithmetic: 2+3*4 → 14
   - Implement operator precedence
   - Test: Complex expressions with parentheses

6. **Basic Execution**
   - Write tests for PRINT and LET
   - Implement interpreter loop
   - Test: Execute "10 LET A=5: PRINT A" → output "5"

### Phase 2: Control Flow (TDD)

7. **GOTO Implementation**
   - Test: Program with GOTO jumps correctly
   - Implement jump to line number

8. **GOSUB/RETURN**
   - Test: Subroutine call and return
   - Implement call stack

9. **FOR/NEXT Loops**
   - Test: Simple FOR loop counting
   - Implement loop counter and stack
   - Test: Nested loops

10. **IF/THEN Statements**
    - Test: Conditional execution
    - Implement condition evaluation

### Phase 3: Advanced Features (TDD)

11. **Arrays (DIM)**
    - Test: DIM A(10), A(5)=42
    - Implement multi-dimensional arrays

12. **String Variables**
    - Test: LET A$="HELLO"
    - Implement string storage and operations

13. **Built-in Functions**
    - Test: PRINT SIN(0) → 0, COS(0) → 1
    - Implement math functions (use C math.h)

14. **INPUT Command**
    - Test: INPUT prompt and variable assignment
    - Implement input parsing

### Phase 4: Graphics (TDD)

15. **SDL2 Setup**
    - Initialize SDL2 window
    - Test: Window opens and closes cleanly

16. **GRAPHICS Command**
    - Test: GRAPHICS 0 (text mode)
    - Implement mode switching
    - Test: Each mode (0-11) has correct resolution

17. **Color System**
    - Test: COLOR command sets drawing color
    - Implement Atari 256-color palette
    - Map to RGB

18. **PLOT and DRAWTO**
    - Test: PLOT sets pixel at x,y
    - Test: DRAWTO draws line
    - Implement Bresenham's line algorithm

19. **SETCOLOR**
    - Test: SETCOLOR changes palette register
    - Implement hue/luminance to RGB conversion

20. **Text Rendering**
    - Test: PRINT in graphics modes
    - Implement character rendering or use SDL_ttf

21. **POSITION and LOCATE**
    - Test: Cursor positioning
    - Implement screen positioning

### Phase 5: Sound (TDD)

22. **SDL2 Audio Setup**
    - Initialize SDL2 audio
    - Test: Audio device opens

23. **SOUND Command**
    - Test: SOUND 0,100,10,8 produces tone
    - Implement POKEY emulation
    - Test: 4 voices simultaneously

### Phase 6: Memory and I/O (TDD)

24. **POKE/PEEK**
    - Test: POKE 708,20: PEEK(708) → 20
    - Implement memory array
    - Special handlers for color registers, screen memory

25. **SLEEP Command**
    - Test: SLEEP 60 waits ~1 second
    - Implement using nanosleep

### Phase 7: REPL and Error Handling

26. **REPL Mode**
    - Interactive prompt
    - Immediate mode execution
    - LIST command to show program

27. **Error Messages**
    - Test: Invalid syntax shows error
    - Implement "ERROR-" messages
    - Handle runtime errors gracefully

### Phase 8: Integration Testing

28. **Classic Programs**
    - Test with actual Atari BASIC programs
    - Graphics demos
    - Sound demos
    - Games

29. **Performance Optimization**
    - Profile execution
    - Optimize hot paths
    - Ensure smooth graphics rendering

## Build System

### Makefile Structure
```makefile
CC = clang
CFLAGS = -std=c11 -Wall -Wextra -O2 `pkg-config --cflags sdl2`
LDFLAGS = `pkg-config --libs sdl2` -lm

SRCS = main.c lexer.c parser.c interpreter.c variables.c expr.c \
       graphics.c sound.c memory.c io.c
OBJS = $(SRCS:.c=.o)
TARGET = ataribasic

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

test: test_lexer test_parser test_expr
	./test_lexer
	./test_parser
	./test_expr

test_lexer: tests/test_lexer.c lexer.c
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

clean:
	rm -f $(OBJS) $(TARGET) test_*
```

## File Structure
```
ataribasic/
├── Makefile
├── requirements.md
├── IMPLEMENTATION_PLAN.md
├── main.c
├── lexer.c / lexer.h
├── parser.c / parser.h
├── interpreter.c / interpreter.h
├── variables.c / variables.h
├── expr.c / expr.h
├── graphics.c / graphics.h
├── sound.c / sound.h
├── memory.c / memory.h
├── io.c / io.h
├── tests/
│   ├── test_framework.h
│   ├── test_lexer.c
│   ├── test_parser.c
│   ├── test_expr.c
│   └── ...
└── samples/
    ├── hello.bas
    ├── graphics_demo.bas
    └── sound_demo.bas
```

## Key Technical Decisions

### Atari Graphics Modes
- Mode 0: 40x24 text (uses SDL_ttf or custom font)
- Mode 1: 20x24 text (large chars)
- Mode 2: 20x12 text
- Mode 3-7: Low-res bitmap (various resolutions)
- Mode 8: High-res 320x192 bitmap
- Mode 9-11: GTIA modes (160x192 with more colors)

### Color System
- Atari uses 8-bit color: 4-bit hue (0-15) + 4-bit luminance (0-15)
- Create lookup table for NTSC Atari palette
- Map to RGB for SDL

### Sound System
- 4 POKEY voices
- Generate square waves, distortion effects
- Use SDL2 audio callback for mixing

### Memory Map (Simplified)
- 708-712: Color registers
- 82-83: Screen margins
- 752: Cursor control
- Additional as needed for compatibility

## Testing Examples

### Example Test: Lexer
```c
int test_lexer_numbers() {
    Token *tokens = tokenize("10 PRINT 42");
    ASSERT_EQ(tokens[0].type, TOKEN_LINE_NUMBER);
    ASSERT_EQ(tokens[0].value.num, 10);
    ASSERT_EQ(tokens[1].type, TOKEN_PRINT);
    ASSERT_EQ(tokens[2].type, TOKEN_NUMBER);
    ASSERT_EQ(tokens[2].value.num, 42);
    return 0;
}
```

### Example Test: Expression Evaluator
```c
int test_expr_arithmetic() {
    double result = eval_expr("2+3*4");
    ASSERT_EQ(result, 14.0);
    return 0;
}
```

### Example Test: Graphics
```c
int test_graphics_mode() {
    graphics_init();
    graphics_mode(8);  // High-res mode
    ASSERT_EQ(get_screen_width(), 320);
    ASSERT_EQ(get_screen_height(), 192);
    graphics_cleanup();
    return 0;
}
```

## Development Workflow

1. Choose next feature from todo list
2. Write test case(s) first
3. Run tests (should fail initially)
4. Implement minimal code to pass tests
5. Run tests again (should pass)
6. Refactor if needed
7. Commit changes
8. Move to next feature

## Success Criteria

The interpreter is complete when:
1. All unit tests pass
2. Can execute classic Atari BASIC programs
3. Graphics modes display correctly
4. Sound commands produce audio
5. POKE/PEEK work for common use cases
6. Performance is acceptable (smooth graphics, responsive input)
7. Error handling matches Atari BASIC behavior

## Estimated Component Complexity

- **Easy**: Lexer, basic parser, variables, PRINT/LET, expressions
- **Medium**: Control flow, arrays, built-in functions, POKE/PEEK, SLEEP
- **Hard**: Graphics system (mode emulation), sound system (POKEY emulation)
- **Complex**: Full Atari compatibility, edge cases, performance optimization

## Next Steps

Start with Phase 1: Foundation
1. Create Makefile and project structure
2. Implement and test lexer
3. Implement and test parser
4. Build up functionality incrementally with tests
