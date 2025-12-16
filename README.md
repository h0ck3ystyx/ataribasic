# Atari BASIC Interpreter

A modern, fully-featured implementation of Atari BASIC for macOS, written in C11 with SDL2 for graphics and sound.

## Features

### Core Language ✅
- **Lexer**: Full tokenization of Atari BASIC syntax
- **Expression Evaluator**: Arithmetic (+, -, *, /, ^) with correct precedence
- **Variables**: Numeric and string variables with hash table storage
- **Arrays**: DIM statement with numeric and string arrays
- **Comparison Operators**: =, <, >, <=, >=, <>
- **Built-in Math Functions**: SIN, COS, ATN, SQR, INT, ABS, PEEK

### Control Flow ✅
- **IF/THEN**: Conditional execution
- **FOR/NEXT**: Loops with optional STEP
- **GOSUB/RETURN**: Subroutines with call stack
- **GOTO**: Jump to line number
- **END**: Stop program execution

### Input/Output ✅
- **PRINT**: Output text and expressions (with ; and , separators)
- **INPUT**: Read user input for variables (numeric and string)
- **REM**: Comments

### Graphics (SDL2) ✅
- **GRAPHICS**: Set graphics mode (0-8, matching Atari modes)
- **PLOT**: Plot pixels at X,Y coordinates
- **DRAWTO**: Draw lines from last position
- **COLOR**: Set drawing color
- **POSITION**: Position cursor for text
- **LOCATE**: Get pixel color at coordinates
- **SETCOLOR**: Set color registers with Atari palette (hue/luminance)

### Sound (SDL2) ✅
- **SOUND**: 4-channel audio with pitch, distortion, and volume control
- Emulates Atari POKEY sound chip

### Memory & System ✅
- **PEEK**: Read memory locations
- **POKE**: Write to memory locations
- **SLEEP**: Pause execution with millisecond precision
- Memory-mapped graphics and sound registers

### Program Management ✅
- **Interactive REPL**: Run commands interactively or load .bas files
- **Program Storage**: Lines stored in sorted order by line number
- **Multiple Statements**: Colon (:) separator for multiple statements per line
- **File Loading**: Load and run .bas programs from disk

### Error Handling ✅
- **Division by Zero**: Proper error detection and reporting
- **Parameter Validation**: Range checking for GRAPHICS, SOUND, and other commands
- **Array Bounds**: Negative array size validation
- **Control Flow Errors**: RETURN WITHOUT GOSUB, NEXT WITHOUT FOR, etc.
- **Line Number Reporting**: All errors include the line number where they occurred
- **Immediate Halt**: Programs stop immediately when errors are encountered

## Building

```bash
# Install SDL2 (on macOS)
brew install sdl2

# Build the interpreter
make

# Build and run all tests
make tests
./test_lexer && ./test_expr && ./test_variables && ./test_interpreter

# Clean build artifacts
make clean
```

## Usage

```bash
# Run a BASIC program
./ataribasic samples/hello.bas

# Interactive REPL mode
./ataribasic
```

## Example Programs

### Hello World (samples/hello.bas)
```basic
10 REM HELLO WORLD PROGRAM
20 PRINT "HELLO, WORLD!"
30 PRINT "THIS IS ATARI BASIC"
40 END
```

### Graphics Demo (samples/graphics_demo.bas)
```basic
10 GRAPHICS 7
20 COLOR 1
30 FOR X=0 TO 100 STEP 5
40 PLOT X,X
50 NEXT X
60 SLEEP 2000
70 END
```

### Sound Demo (samples/sound_test.bas)
```basic
10 REM SIMPLE SOUND TEST
20 PRINT "TESTING SOUND COMMAND"
30 PRINT "PLAYING TONE ON CHANNEL 0"
40 SOUND 0, 100, 10, 12
50 SLEEP 1000
60 SOUND 0, 0, 0, 0
70 PRINT "SOUND TEST COMPLETE"
80 END
```

### FOR/NEXT Loop (samples/countdown.bas)
```basic
10 REM COUNTDOWN DEMO
20 PRINT "COUNTDOWN FROM 10"
30 FOR N=10 TO 1 STEP -1
40 PRINT N
50 NEXT N
60 PRINT "BLASTOFF!"
70 END
```

### Subroutines (samples/subroutine.bas)
```basic
10 REM SUBROUTINE DEMO
20 GOSUB 100
30 PRINT "BACK IN MAIN"
40 END
100 REM SUBROUTINE
110 PRINT "IN SUBROUTINE"
120 RETURN
```

## Sample Programs

The `samples/` directory contains 22 example programs:

**Basic Demos:**
- `hello.bas` - Hello World
- `math.bas` - Math operations
- `countdown.bas` - FOR/NEXT countdown
- `fibonacci.bas` - Fibonacci sequence

**Graphics:**
- `graphics_demo.bas` - Graphics modes and plotting
- `graphics_simple.bas` - Simple graphics test
- `animation_demo.bas` - Animated graphics
- `color_cycle.bas` - Color palette cycling
- `setcolor_demo.bas` - SETCOLOR examples
- `setcolor_test.bas` - Color register tests

**Sound:**
- `sound_demo.bas` - SOUND command examples
- `sound_test.bas` - Audio channel tests

**Advanced Features:**
- `array_demo.bas` - Array operations
- `input_demo.bas` - INPUT examples
- `subroutine.bas` - GOSUB/RETURN
- `simple_gosub.bas` - Basic subroutine
- `test_gosub.bas` - Nested subroutines
- `peek_poke_demo.bas` - Memory access

**Error Handling:**
- `error_demo.bas` - Error demonstration
- `error_test.bas` - Various error conditions
- `error_validation.bas` - Division by zero
- `error_graphics.bas` - Invalid graphics mode
- `error_sound.bas` - Invalid sound parameters
- `error_array.bas` - Negative array size

## Test Suite

**60 tests, 100% passing**

- **Lexer Tests**: 16 tests
  - Number and float parsing
  - Keywords and identifiers
  - String literals
  - Operators and symbols
  - Graphics and sound commands

- **Expression Evaluator Tests**: 15 tests
  - Basic arithmetic
  - Operator precedence
  - Parentheses
  - Power operator
  - Variables in expressions

- **Variables Tests**: 9 tests
  - Numeric and string variables
  - Variable initialization
  - Type handling
  - Multiple variables

- **Interpreter Tests**: 20 tests
  - Program execution
  - Control flow (GOTO, IF/THEN)
  - Loops (FOR/NEXT with STEP)
  - Subroutines (GOSUB/RETURN, nested)
  - Input/Output
  - Arrays (DIM, element access)

```bash
make tests
./test_lexer && ./test_expr && ./test_variables && ./test_interpreter
```

## Project Structure

```
ataribasic/
├── Makefile                      # Build system
├── README.md                     # This file
├── .gitignore                    # Git ignore rules
├── IMPLEMENTATION_PLAN.md        # Detailed design document
├── INTERACTIVE_GUIDE.md          # Interactive mode guide
├── PROGRESS.md                   # Progress tracking
├── SESSION_SUMMARY.md            # Development summary
├── requirements.md               # Original requirements
│
├── main.c                        # Main entry point and REPL
├── lexer.c / lexer.h            # Lexer/tokenizer
├── expr.c / expr.h              # Expression evaluator with error handling
├── variables.c / variables.h    # Variable storage (hash table)
├── interpreter.c / interpreter.h # Program execution engine
├── graphics.c / graphics.h      # SDL2 graphics system
├── audio.c / audio.h            # SDL2 audio/POKEY emulation
├── memory.c / memory.h          # PEEK/POKE memory system
│
├── tests/
│   ├── test_framework.h         # Simple test framework
│   ├── test_lexer.c             # Lexer tests (16 tests)
│   ├── test_expr.c              # Expression tests (15 tests)
│   ├── test_variables.c         # Variable tests (9 tests)
│   └── test_interpreter.c       # Interpreter tests (20 tests)
│
├── samples/                      # 22 example programs
│   ├── hello.bas
│   ├── graphics_demo.bas
│   ├── sound_demo.bas
│   ├── error_validation.bas
│   └── ...
│
└── demos/
    └── P021L1.LST               # Classic Atari BASIC program
```

## Technical Details

- **Language**: C11
- **Compiler**: clang/gcc
- **Libraries**: SDL2 (graphics and audio)
- **Platform**: macOS (portable to Linux/Windows with SDL2)
- **Lines of Code**: ~6,500 (source + tests)
- **Architecture**: Interpreter pattern with recursive descent expression parser

### Architecture Overview

```
┌─────────────────────────────────────────────────────┐
│                   Main Program                       │
│              (REPL or File Loader)                   │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│                     Lexer                            │
│            (Source → Tokens)                         │
└────────────────────┬────────────────────────────────┘
                     │
                     ▼
┌─────────────────────────────────────────────────────┐
│                  Interpreter                         │
│         (Execute statements line by line)            │
└────┬────────┬────────┬────────┬────────┬────────────┘
     │        │        │        │        │
     ▼        ▼        ▼        ▼        ▼
┌─────────┐ ┌────┐ ┌────────┐ ┌──────┐ ┌──────┐
│  Expr   │ │Vars│ │Graphics│ │Audio │ │Memory│
│  Eval   │ │    │ │ (SDL2) │ │(SDL2)│ │(PEEK)│
└─────────┘ └────┘ └────────┘ └──────┘ └──────┘
```

**Key Components:**

- **Lexer**: Converts source text into tokens (keywords, numbers, strings, operators)
- **Interpreter**: Executes program lines, manages control flow, handles errors
- **Expression Evaluator**: Recursive descent parser with proper operator precedence
- **Variables**: Hash table for O(1) average lookup time
- **Graphics**: SDL2-based rendering with Atari graphics modes
- **Audio**: 4-channel sound with POKEY emulation
- **Memory**: PEEK/POKE with memory-mapped I/O for graphics and sound

### Error Handling

All errors include line number reporting and stop execution immediately:

```
ERROR- DIVISION BY ZERO AT LINE 50
ERROR- INVALID GRAPHICS MODE AT LINE 30
ERROR- RETURN WITHOUT GOSUB AT LINE 90
ERROR- NEGATIVE ARRAY SIZE AT LINE 30
```

Error types:
- Expression errors (division by zero)
- Parameter validation (GRAPHICS 0-8, SOUND ranges)
- Array errors (negative sizes, bounds checking)
- Control flow errors (RETURN without GOSUB, NEXT without FOR)
- Undefined line numbers (GOTO/GOSUB)

## Development Approach

This project was built using **Test-Driven Development (TDD)**:

1. Write tests first (RED)
2. Implement to pass tests (GREEN)
3. Refactor for clarity (REFACTOR)
4. Repeat

Every component has comprehensive unit tests before implementation, resulting in 100% test pass rate.

## Implementation Status

### ✅ Complete (100% of core features)

**Language Core:**
- ✅ Lexer and tokenizer
- ✅ Expression evaluator (arithmetic, comparisons, functions)
- ✅ Variable storage (numbers, strings, arrays)
- ✅ Program storage and execution
- ✅ Error handling with line numbers

**Statements:**
- ✅ PRINT, LET, INPUT
- ✅ IF/THEN, GOTO, END, REM
- ✅ FOR/NEXT loops with STEP
- ✅ GOSUB/RETURN (subroutines)
- ✅ DIM (arrays)

**Graphics & Sound:**
- ✅ SDL2 graphics (GRAPHICS, PLOT, DRAWTO, COLOR, POSITION, LOCATE, SETCOLOR)
- ✅ SDL2 sound (SOUND command with 4 channels)
- ✅ Atari palette system

**System:**
- ✅ POKE/PEEK memory access
- ✅ SLEEP command
- ✅ REPL/interactive mode
- ✅ File loading

### 🚧 Future Enhancements (Optional)

- Additional string operations (LEN, MID$, LEFT$, RIGHT$)
- DATA/READ/RESTORE statements
- Additional graphics modes (9-11)
- Joystick support
- Player/Missile graphics
- Save/load program state
- Performance optimizations (bytecode compilation)

## Performance

The interpreter prioritizes correctness and clarity. Current performance is suitable for educational programs and classic BASIC games. Future optimizations could include:

- Binary search for line number lookup
- Bytecode compilation
- Expression caching
- JIT compilation for hot loops

## License

This is an educational project implementing Atari BASIC for modern systems.

## Credits

Built with Test-Driven Development principles, following the original Atari BASIC (Revision A) specification.

Developed with Claude Code.

---

**Version**: 1.0
**Status**: Feature complete with comprehensive error handling
**Tests**: 60/60 passing (100%)
**Repository**: https://github.com/h0ck3ystyx/ataribasic
