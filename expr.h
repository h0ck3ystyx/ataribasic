#ifndef EXPR_H
#define EXPR_H

#include "lexer.h"

/* Expression result can be a number or string */
typedef enum {
    EXPR_NUMBER,
    EXPR_STRING,
    EXPR_ERROR
} ExprType;

typedef struct {
    ExprType type;
    union {
        double number;
        char *string;
    } value;
    char *error_msg;  /* Error message if type == EXPR_ERROR */
} ExprResult;

/* Forward declarations */
typedef struct Variables Variables;
typedef struct Memory Memory;

/* Evaluate an expression from tokens
 * Returns the result of the expression
 * tokens: array of tokens
 * count: number of tokens
 * pos: pointer to current position in token array (will be advanced)
 * vars: variable storage (can be NULL if no variables)
 * mem: memory system (can be NULL if no PEEK support needed)
 */
ExprResult expr_eval(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);

/* Evaluate a simple expression from a string (for testing) */
ExprResult expr_eval_string(const char *input, Variables *vars);

/* Free expression result (for strings) */
void expr_result_free(ExprResult *result);

#endif /* EXPR_H */
