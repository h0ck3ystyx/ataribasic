#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "lexer.h"
#include "variables.h"
#include "graphics.h"
#include "memory.h"
#include "audio.h"

/* Program line structure */
typedef struct ProgramLine {
    int line_number;
    Token *tokens;
    size_t token_count;
    struct ProgramLine *next;
} ProgramLine;

/* FOR loop state */
typedef struct ForLoop {
    char var_name[64];         /* Loop variable name */
    double limit;              /* TO value */
    double step;               /* STEP value */
    ProgramLine *start_line;   /* Line where FOR appears */
    size_t start_pos;          /* Position after FOR statement */
} ForLoop;

/* Interpreter state */
typedef struct Interpreter {
    ProgramLine *program;      /* Linked list of program lines */
    Variables *vars;           /* Variable storage */
    Graphics *gfx;             /* Graphics system */
    Memory *mem;               /* Memory system (PEEK/POKE) */
    Audio *audio;              /* Audio system (SOUND) */
    ProgramLine *current_line; /* Currently executing line */
    int running;               /* Is program running? */
    int error;                 /* Error flag */
    char error_msg[256];       /* Error message */

    /* Call stack for GOSUB/RETURN */
    ProgramLine *call_stack[100];
    int call_stack_top;

    /* FOR loop stack */
    ForLoop for_stack[20];
    int for_stack_top;
} Interpreter;

/* Create and destroy interpreter */
Interpreter *interpreter_create();
void interpreter_free(Interpreter *interp);

/* Program management */
void interpreter_add_line(Interpreter *interp, int line_number, const char *line_text);
void interpreter_delete_line(Interpreter *interp, int line_number);
void interpreter_clear_program(Interpreter *interp);
void interpreter_list_program(Interpreter *interp);

/* Execution */
void interpreter_run(Interpreter *interp);
void interpreter_execute_line(Interpreter *interp, const char *line_text);
ProgramLine *interpreter_find_line(Interpreter *interp, int line_number);

/* Error handling */
void interpreter_set_error(Interpreter *interp, const char *msg);
const char *interpreter_get_error(Interpreter *interp);
int interpreter_has_error(Interpreter *interp);
void interpreter_clear_error(Interpreter *interp);

#endif /* INTERPRETER_H */
