# Interactive Mode Guide

## Starting Interactive Mode

Simply run the interpreter without any arguments:

```bash
./ataribasic
```

## Commands

### Immediate Mode
Type commands without line numbers to execute them immediately:

```
PRINT "HELLO"
PRINT 2+2
LET A=10
PRINT A*5
```

### Program Mode
Type lines with line numbers to add them to your program:

```
10 PRINT "HELLO WORLD"
20 FOR I=1 TO 10
30 PRINT I
40 NEXT I
```

### Special Commands

- **LIST** - Display the current program
- **RUN** - Execute the program
- **NEW** - Clear the program and start fresh
- **BYE** or **EXIT** - Exit the interpreter

### Deleting Lines
Type just a line number to delete that line:

```
10
```

This deletes line 10 from your program.

## Example Session

```
READY
10 PRINT "COUNTING DEMO"
READY
20 FOR I=1 TO 5
READY
30 PRINT I; "SQUARED ="; I*I
READY
40 NEXT I
READY
LIST
10 PRINT "COUNTING DEMO" EOF
20 FOR I EQUALS 1 TO 5 EOF
30 PRINT I SEMICOLON "SQUARED =" SEMICOLON I MULTIPLY I EOF
40 NEXT I EOF
READY
RUN
COUNTING DEMO
 1 SQUARED = 1
 2 SQUARED = 4
 3 SQUARED = 9
 4 SQUARED = 16
 5 SQUARED = 25
READY
BYE
```

## Features Available in Interactive Mode

All Atari BASIC features work in interactive mode:

- Variables and arrays (DIM)
- Math expressions and functions (SIN, COS, SQR, etc.)
- Control flow (IF/THEN, FOR/NEXT, GOSUB/RETURN)
- Graphics (GRAPHICS, PLOT, DRAWTO, COLOR)
- Memory access (PEEK/POKE)
- Input/output (PRINT, INPUT)
- Timing (SLEEP)

## Tips

1. Use immediate mode to test expressions and try out commands
2. Build programs incrementally by adding lines one at a time
3. Use LIST to review your program before running
4. Variables set in immediate mode persist until you use NEW
5. You can mix immediate mode and program mode freely
