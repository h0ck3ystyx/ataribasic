#include "expr.h"
#include "variables.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

/* Forward declarations for recursive descent parser */
static ExprResult parse_expression(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);
static ExprResult parse_comparison(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);
static ExprResult parse_additive(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);
static ExprResult parse_multiplicative(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);
static ExprResult parse_power(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);
static ExprResult parse_unary(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);
static ExprResult parse_primary(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem);

/* Helper to create number result */
static ExprResult make_number(double value) {
    ExprResult result;
    result.type = EXPR_NUMBER;
    result.value.number = value;
    result.error_msg = NULL;
    return result;
}

/* Helper to create string result */
static ExprResult make_string(const char *str) {
    ExprResult result;
    result.type = EXPR_STRING;
    result.value.string = strdup(str);
    result.error_msg = NULL;
    return result;
}

/* Helper to create error result */
static ExprResult make_error(const char *msg) {
    ExprResult result;
    result.type = EXPR_ERROR;
    result.value.number = 0;
    result.error_msg = strdup(msg);
    return result;
}

/* Helper to get current token */
static Token *current_token(Token *tokens, size_t count, size_t *pos) {
    if (*pos >= count) {
        return NULL;
    }
    return &tokens[*pos];
}

/* Helper to advance to next token */
static void advance(size_t *pos) {
    (*pos)++;
}

/* Helper to check if current token matches type */
static int match(Token *tokens, size_t count, size_t *pos, TokenType type) {
    Token *tok = current_token(tokens, count, pos);
    if (tok && tok->type == type) {
        advance(pos);
        return 1;
    }
    return 0;
}

/* Parse primary expression: number, variable, or parenthesized expression */
static ExprResult parse_primary(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    Token *tok = current_token(tokens, count, pos);

    if (!tok) {
        return make_number(0);
    }

    /* Number literal */
    if (tok->type == TOKEN_NUMBER) {
        double value = tok->value.number;
        advance(pos);
        return make_number(value);
    }

    /* String literal */
    if (tok->type == TOKEN_STRING) {
        char *str = tok->value.string;
        advance(pos);
        return make_string(str);
    }

    /* Variable or array access */
    if (tok->type == TOKEN_IDENTIFIER) {
        char *name = tok->value.string;
        advance(pos);

        /* Check for array indexing */
        Token *next_tok = current_token(tokens, count, pos);
        if (next_tok && next_tok->type == TOKEN_LPAREN) {
            advance(pos);  /* consume '(' */

            /* Evaluate index expression */
            ExprResult index_result = parse_expression(tokens, count, pos, vars, mem);
            int index = (int)index_result.value.number;
            expr_result_free(&index_result);

            match(tokens, count, pos, TOKEN_RPAREN);  /* consume ')' */

            if (vars) {
                /* Check if it's a string array */
                size_t len = strlen(name);
                if (len > 0 && name[len - 1] == '$') {
                    const char *str_value = variables_get_string_array_element(vars, name, index);
                    return make_string(str_value);
                } else {
                    double num_value = variables_get_array_element(vars, name, index);
                    return make_number(num_value);
                }
            }

            return make_number(0);
        }

        /* Regular variable (not array) */
        if (vars) {
            /* Check if it's a string variable (ends with $) */
            size_t len = strlen(name);
            if (len > 0 && name[len - 1] == '$') {
                /* String variable */
                const char *str_value = variables_get_string(vars, name);
                return make_string(str_value);
            } else {
                /* Numeric variable */
                double num_value = variables_get_number(vars, name);
                return make_number(num_value);
            }
        }

        /* No variable storage - return 0 */
        return make_number(0);
    }

    /* Parenthesized expression */
    if (tok->type == TOKEN_LPAREN) {
        advance(pos);  /* consume '(' */
        ExprResult result = parse_expression(tokens, count, pos, vars, mem);
        match(tokens, count, pos, TOKEN_RPAREN);  /* consume ')' */
        return result;
    }

    /* PEEK function */
    if (tok->type == TOKEN_PEEK) {
        advance(pos);
        match(tokens, count, pos, TOKEN_LPAREN);  /* consume '(' */
        ExprResult addr_result = parse_expression(tokens, count, pos, vars, mem);
        int address = (int)addr_result.value.number;
        expr_result_free(&addr_result);
        match(tokens, count, pos, TOKEN_RPAREN);  /* consume ')' */

        /* Read from memory */
        int value = mem ? memory_peek(mem, address) : 0;
        return make_number(value);
    }

    /* Built-in functions */
    if (tok->type == TOKEN_SIN || tok->type == TOKEN_COS ||
        tok->type == TOKEN_ATN || tok->type == TOKEN_SQR ||
        tok->type == TOKEN_INT || tok->type == TOKEN_ABS) {
        TokenType func_type = tok->type;
        advance(pos);
        match(tokens, count, pos, TOKEN_LPAREN);  /* consume '(' */
        ExprResult arg = parse_expression(tokens, count, pos, vars, mem);
        match(tokens, count, pos, TOKEN_RPAREN);  /* consume ')' */

        if (arg.type != EXPR_NUMBER) {
            return make_number(0);  /* Error: function requires numeric argument */
        }

        double result = 0;
        switch (func_type) {
            case TOKEN_SIN: result = sin(arg.value.number); break;
            case TOKEN_COS: result = cos(arg.value.number); break;
            case TOKEN_ATN: result = atan(arg.value.number); break;
            case TOKEN_SQR: result = sqrt(arg.value.number); break;
            case TOKEN_INT: result = floor(arg.value.number); break;
            case TOKEN_ABS: result = fabs(arg.value.number); break;
            default: result = 0; break;
        }

        return make_number(result);
    }

    /* Unknown token */
    return make_number(0);
}

/* Parse unary expression: -expr */
static ExprResult parse_unary(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    Token *tok = current_token(tokens, count, pos);

    if (tok && tok->type == TOKEN_MINUS) {
        advance(pos);
        ExprResult operand = parse_unary(tokens, count, pos, vars, mem);
        if (operand.type == EXPR_NUMBER) {
            operand.value.number = -operand.value.number;
        }
        return operand;
    }

    return parse_primary(tokens, count, pos, vars, mem);
}

/* Parse power expression: base^exponent (right associative) */
static ExprResult parse_power(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    ExprResult left = parse_unary(tokens, count, pos, vars, mem);

    while (match(tokens, count, pos, TOKEN_POWER)) {
        ExprResult right = parse_power(tokens, count, pos, vars, mem);  /* Right associative */
        if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
            left.value.number = pow(left.value.number, right.value.number);
        }
    }

    return left;
}

/* Parse multiplicative expression: * / */
static ExprResult parse_multiplicative(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    ExprResult left = parse_power(tokens, count, pos, vars, mem);

    while (1) {
        Token *tok = current_token(tokens, count, pos);
        if (!tok) break;

        if (tok->type == TOKEN_MULTIPLY) {
            advance(pos);
            ExprResult right = parse_power(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                left.value.number *= right.value.number;
            }
        } else if (tok->type == TOKEN_DIVIDE) {
            advance(pos);
            ExprResult right = parse_power(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                if (right.value.number != 0) {
                    left.value.number /= right.value.number;
                } else {
                    /* Division by zero error */
                    expr_result_free(&left);
                    left = make_error("DIVISION BY ZERO");
                }
            }
            expr_result_free(&right);
        } else {
            break;
        }
    }

    return left;
}

/* Parse additive expression: + - */
static ExprResult parse_additive(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    ExprResult left = parse_multiplicative(tokens, count, pos, vars, mem);

    while (1) {
        Token *tok = current_token(tokens, count, pos);
        if (!tok) break;

        if (tok->type == TOKEN_PLUS) {
            advance(pos);
            ExprResult right = parse_multiplicative(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                left.value.number += right.value.number;
            }
        } else if (tok->type == TOKEN_MINUS) {
            advance(pos);
            ExprResult right = parse_multiplicative(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                left.value.number -= right.value.number;
            }
        } else {
            break;
        }
    }

    return left;
}

/* Parse comparison expression: =, <, >, <=, >=, <> */
static ExprResult parse_comparison(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    ExprResult left = parse_additive(tokens, count, pos, vars, mem);

    while (1) {
        Token *tok = current_token(tokens, count, pos);
        if (!tok) break;

        int is_comparison = 0;
        double result = 0;

        if (tok->type == TOKEN_EQUALS) {
            advance(pos);
            ExprResult right = parse_additive(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                result = (left.value.number == right.value.number) ? 1.0 : 0.0;
                is_comparison = 1;
            }
            expr_result_free(&right);
        } else if (tok->type == TOKEN_NE) {
            advance(pos);
            ExprResult right = parse_additive(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                result = (left.value.number != right.value.number) ? 1.0 : 0.0;
                is_comparison = 1;
            }
            expr_result_free(&right);
        } else if (tok->type == TOKEN_LT) {
            advance(pos);
            ExprResult right = parse_additive(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                result = (left.value.number < right.value.number) ? 1.0 : 0.0;
                is_comparison = 1;
            }
            expr_result_free(&right);
        } else if (tok->type == TOKEN_GT) {
            advance(pos);
            ExprResult right = parse_additive(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                result = (left.value.number > right.value.number) ? 1.0 : 0.0;
                is_comparison = 1;
            }
            expr_result_free(&right);
        } else if (tok->type == TOKEN_LE) {
            advance(pos);
            ExprResult right = parse_additive(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                result = (left.value.number <= right.value.number) ? 1.0 : 0.0;
                is_comparison = 1;
            }
            expr_result_free(&right);
        } else if (tok->type == TOKEN_GE) {
            advance(pos);
            ExprResult right = parse_additive(tokens, count, pos, vars, mem);
            if (left.type == EXPR_NUMBER && right.type == EXPR_NUMBER) {
                result = (left.value.number >= right.value.number) ? 1.0 : 0.0;
                is_comparison = 1;
            }
            expr_result_free(&right);
        }

        if (is_comparison) {
            expr_result_free(&left);
            left = make_number(result);
        } else {
            break;
        }
    }

    return left;
}

/* Parse top-level expression */
static ExprResult parse_expression(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    return parse_comparison(tokens, count, pos, vars, mem);
}

/* Public API */
ExprResult expr_eval(Token *tokens, size_t count, size_t *pos, Variables *vars, Memory *mem) {
    return parse_expression(tokens, count, pos, vars, mem);
}

ExprResult expr_eval_string(const char *input, Variables *vars) {
    size_t count;
    Token *tokens = lexer_tokenize_all(input, &count);

    size_t pos = 0;
    ExprResult result = parse_expression(tokens, count, &pos, vars, NULL);

    tokens_free(tokens, count);
    return result;
}

void expr_result_free(ExprResult *result) {
    if (result->type == EXPR_STRING && result->value.string != NULL) {
        free(result->value.string);
        result->value.string = NULL;
    }
    if (result->error_msg != NULL) {
        free(result->error_msg);
        result->error_msg = NULL;
    }
}
