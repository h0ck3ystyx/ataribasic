# Atari BASIC Interpreter

A modern implementation of Atari BASIC for macOS, written in C11 with SDL2 for graphics and sound.

## Features Implemented ✅

### Core Language
- **Lexer**: Full tokenization of Atari BASIC syntax
- **Expression Evaluator**: Arithmetic (+, -, *, /, ^) with correct precedence
- **Variables**: Numeric and string variables with hash table storage
- **Comparison Operators**: =, <, >, <=, >=, <>
- **Built-in Math Functions**: SIN, COS, ATN, SQR, INT, ABS

### Statements
- **PRINT**: Output text and expressions (with ; and , separators)
- **LET**: Variable assignment (LET is optional)
- **IF/THEN**: Conditional execution
- **GOTO**: Jump to line number
- **END**: Stop program execution
- **REM**: Comments

### Program Management
- Loads .bas files from disk
- Stores lines in sorted order by line number
- Execute complete programs
- Multiple statements per line (: separator)

## Building

```bash
# Install SDL2 (on macOS)
brew install sdl2

# Build
make

# Run tests
make test

# Clean
make clean
```

## Usage

```bash
./ataribasic program.bas
```

## Example Programs

### Hello World (samples/hello.bas)
```basic
10 REM HELLO WORLD PROGRAM
20 PRINT "HELLO, WORLD!"
30 PRINT "THIS IS ATARI BASIC"
40 END
```

### Math Demo (samples/math.bas)
```basic
10 REM MATH DEMO
20 PRINT "BASIC MATH OPERATIONS"
30 LET A=10
40 LET B=3
50 PRINT "A + B =";A+B
60 PRINT "A * B =";A*B
70 PRINT "A ^ B =";A^B
80 END
```

### Countdown (samples/countdown.bas)
```basic
10 REM COUNTDOWN DEMO
20 LET N=10
30 PRINT "COUNTDOWN FROM";N
40 PRINT N
50 LET N=N-1
60 IF N>0 THEN GOTO 40
70 PRINT "BLASTOFF!"
80 END
```

## Test Suite

**51 tests, 100% passing**

- Lexer: 16 tests
- Expression Evaluator: 15 tests
- Variables: 9 tests
- Interpreter: 11 tests

```bash
make test
```

## Project Structure

```
ataribasic/
├── Makefile                      # Build system
├── README.md                     # This file
├── IMPLEMENTATION_PLAN.md        # Detailed design doc
├── PROGRESS.md                   # Progress tracking
├── requirements.md               # Original requirements
│
├── main.c                        # Main entry point
├── lexer.c / lexer.h            # Lexer/tokenizer
├── expr.c / expr.h              # Expression evaluator
├── variables.c / variables.h    # Variable storage
├── interpreter.c / interpreter.h # Program execution
│
├── tests/
│   ├── test_framework.h         # Test framework
│   ├── test_lexer.c             # Lexer tests
│   ├── test_expr.c              # Expression tests
│   ├── test_variables.c         # Variable tests
│   └── test_interpreter.c       # Interpreter tests
│
└── samples/
    ├── hello.bas                # Hello world
    ├── math.bas                 # Math demo
    └── countdown.bas            # IF/THEN/GOTO demo
```

## Development Approach

This project was built using **Test-Driven Development (TDD)**:

1. Write tests first (RED)
2. Implement to pass tests (GREEN)
3. Refactor for clarity (REFACTOR)
4. Repeat

Every component has comprehensive unit tests before implementation.

## Implementation Status

### ✅ Complete (~35% of total project)
- Lexer and tokenizer
- Expression evaluator (arithmetic, comparisons)
- Variable storage (numbers and strings)
- Program storage and execution
- PRINT, LET, IF/THEN, GOTO, END, REM
- File loading and program execution
- Error handling (basic)

### 🚧 TODO
- GOSUB/RETURN (subroutines)
- FOR/NEXT loops
- INPUT command
- DIM and arrays
- SDL2 graphics (GRAPHICS, PLOT, DRAWTO, COLOR, SETCOLOR)
- SDL2 sound (SOUND command, POKEY emulation)
- POKE/PEEK memory access
- SLEEP command
- REPL/interactive mode
- Additional built-in functions
- String operations
- DATA/READ/RESTORE

## Technical Details

- **Language**: C11
- **Build**: clang/gcc via Makefile
- **Libraries**: SDL2 (for graphics/sound)
- **Platform**: macOS (portable to Linux)
- **Lines of Code**: ~2,500 (source + tests)

### Architecture

**Lexer** → **Parser/Interpreter** → **Expression Evaluator** → **Variables**
                ↓
         **Program Storage**

- **Lexer**: Converts source text into tokens
- **Interpreter**: Executes program lines and statements
- **Expression Evaluator**: Recursive descent parser with correct operator precedence
- **Variables**: Hash table for O(1) average lookups

## Performance

The interpreter prioritizes correctness over speed at this stage. Future optimizations:
- Caching tokenized programs
- Binary search for line lookup
- JIT compilation for hot loops (advanced)

## License

This is an educational project implementing Atari BASIC for modern systems.

## Credits

Built with Test-Driven Development principles, following the original Atari BASIC (Revision A) specification.

---

**Version**: 0.2
**Status**: Core language functional, graphics/sound pending
**Tests**: 51/51 passing (100%)
