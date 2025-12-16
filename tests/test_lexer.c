#include <stdio.h>
#include <stdlib.h>
#include "test_framework.h"
#include "../lexer.h"

static int total = 0;
static int passed = 0;
static int failed = 0;

/* Test: Tokenize a simple number */
int test_lexer_number() {
    size_t count;
    Token *tokens = lexer_tokenize_all("42", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 2);  /* NUMBER + EOF */
    ASSERT_EQ(tokens[0].type, TOKEN_NUMBER);
    ASSERT_DOUBLE_EQ(tokens[0].value.number, 42.0);
    ASSERT_EQ(tokens[1].type, TOKEN_EOF);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize a floating point number */
int test_lexer_float() {
    size_t count;
    Token *tokens = lexer_tokenize_all("3.14159", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 2);
    ASSERT_EQ(tokens[0].type, TOKEN_NUMBER);
    ASSERT_DOUBLE_EQ(tokens[0].value.number, 3.14159);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize PRINT keyword */
int test_lexer_print_keyword() {
    size_t count;
    Token *tokens = lexer_tokenize_all("PRINT", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 2);
    ASSERT_EQ(tokens[0].type, TOKEN_PRINT);
    ASSERT_EQ(tokens[1].type, TOKEN_EOF);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Keywords are case-insensitive */
int test_lexer_case_insensitive() {
    size_t count;
    Token *tokens = lexer_tokenize_all("print Print pRiNt", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 4);  /* 3 PRINT tokens + EOF */
    ASSERT_EQ(tokens[0].type, TOKEN_PRINT);
    ASSERT_EQ(tokens[1].type, TOKEN_PRINT);
    ASSERT_EQ(tokens[2].type, TOKEN_PRINT);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize string literal */
int test_lexer_string() {
    size_t count;
    Token *tokens = lexer_tokenize_all("\"HELLO WORLD\"", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 2);
    ASSERT_EQ(tokens[0].type, TOKEN_STRING);
    ASSERT_STR_EQ(tokens[0].value.string, "HELLO WORLD");

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize variable name */
int test_lexer_identifier() {
    size_t count;
    Token *tokens = lexer_tokenize_all("A", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 2);
    ASSERT_EQ(tokens[0].type, TOKEN_IDENTIFIER);
    ASSERT_STR_EQ(tokens[0].value.string, "A");

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize string variable (with $ suffix) */
int test_lexer_string_variable() {
    size_t count;
    Token *tokens = lexer_tokenize_all("A$", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 2);
    ASSERT_EQ(tokens[0].type, TOKEN_IDENTIFIER);
    ASSERT_STR_EQ(tokens[0].value.string, "A$");

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize operators */
int test_lexer_operators() {
    size_t count;
    /* Use spaces to separate < and > so they're not parsed as <> */
    Token *tokens = lexer_tokenize_all("+-*/^=< ><=>=<>()", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(tokens[0].type, TOKEN_PLUS);
    ASSERT_EQ(tokens[1].type, TOKEN_MINUS);
    ASSERT_EQ(tokens[2].type, TOKEN_MULTIPLY);
    ASSERT_EQ(tokens[3].type, TOKEN_DIVIDE);
    ASSERT_EQ(tokens[4].type, TOKEN_POWER);
    ASSERT_EQ(tokens[5].type, TOKEN_EQUALS);
    ASSERT_EQ(tokens[6].type, TOKEN_LT);
    ASSERT_EQ(tokens[7].type, TOKEN_GT);
    ASSERT_EQ(tokens[8].type, TOKEN_LE);
    ASSERT_EQ(tokens[9].type, TOKEN_GE);
    ASSERT_EQ(tokens[10].type, TOKEN_NE);
    ASSERT_EQ(tokens[11].type, TOKEN_LPAREN);
    ASSERT_EQ(tokens[12].type, TOKEN_RPAREN);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize a complete BASIC line */
int test_lexer_basic_line() {
    size_t count;
    Token *tokens = lexer_tokenize_all("10 PRINT \"HELLO\"", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 4);  /* NUMBER(10), PRINT, STRING, EOF */
    ASSERT_EQ(tokens[0].type, TOKEN_NUMBER);
    ASSERT_DOUBLE_EQ(tokens[0].value.number, 10.0);
    ASSERT_EQ(tokens[1].type, TOKEN_PRINT);
    ASSERT_EQ(tokens[2].type, TOKEN_STRING);
    ASSERT_STR_EQ(tokens[2].value.string, "HELLO");

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize LET statement */
int test_lexer_let_statement() {
    size_t count;
    Token *tokens = lexer_tokenize_all("LET A=42", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 5);  /* LET, A, =, 42, EOF */
    ASSERT_EQ(tokens[0].type, TOKEN_LET);
    ASSERT_EQ(tokens[1].type, TOKEN_IDENTIFIER);
    ASSERT_STR_EQ(tokens[1].value.string, "A");
    ASSERT_EQ(tokens[2].type, TOKEN_EQUALS);
    ASSERT_EQ(tokens[3].type, TOKEN_NUMBER);
    ASSERT_DOUBLE_EQ(tokens[3].value.number, 42.0);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Tokenize expression with spaces */
int test_lexer_expression() {
    size_t count;
    Token *tokens = lexer_tokenize_all("2 + 3 * 4", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 6);  /* 2, +, 3, *, 4, EOF */
    ASSERT_EQ(tokens[0].type, TOKEN_NUMBER);
    ASSERT_DOUBLE_EQ(tokens[0].value.number, 2.0);
    ASSERT_EQ(tokens[1].type, TOKEN_PLUS);
    ASSERT_EQ(tokens[2].type, TOKEN_NUMBER);
    ASSERT_DOUBLE_EQ(tokens[2].value.number, 3.0);
    ASSERT_EQ(tokens[3].type, TOKEN_MULTIPLY);
    ASSERT_EQ(tokens[4].type, TOKEN_NUMBER);
    ASSERT_DOUBLE_EQ(tokens[4].value.number, 4.0);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Graphics commands */
int test_lexer_graphics_commands() {
    size_t count;
    Token *tokens = lexer_tokenize_all("GRAPHICS PLOT DRAWTO COLOR", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(tokens[0].type, TOKEN_GRAPHICS);
    ASSERT_EQ(tokens[1].type, TOKEN_PLOT);
    ASSERT_EQ(tokens[2].type, TOKEN_DRAWTO);
    ASSERT_EQ(tokens[3].type, TOKEN_COLOR);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Sound and memory commands */
int test_lexer_sound_memory() {
    size_t count;
    Token *tokens = lexer_tokenize_all("SOUND POKE PEEK SLEEP", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(tokens[0].type, TOKEN_SOUND);
    ASSERT_EQ(tokens[1].type, TOKEN_POKE);
    ASSERT_EQ(tokens[2].type, TOKEN_PEEK);
    ASSERT_EQ(tokens[3].type, TOKEN_SLEEP);

    tokens_free(tokens, count);
    return 0;
}

/* Test: Colon separator for multiple statements */
int test_lexer_colon() {
    size_t count;
    Token *tokens = lexer_tokenize_all("A=1:B=2", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(tokens[0].type, TOKEN_IDENTIFIER);
    ASSERT_EQ(tokens[1].type, TOKEN_EQUALS);
    ASSERT_EQ(tokens[2].type, TOKEN_NUMBER);
    ASSERT_EQ(tokens[3].type, TOKEN_COLON);
    ASSERT_EQ(tokens[4].type, TOKEN_IDENTIFIER);
    ASSERT_EQ(tokens[5].type, TOKEN_EQUALS);
    ASSERT_EQ(tokens[6].type, TOKEN_NUMBER);

    tokens_free(tokens, count);
    return 0;
}

/* Test: REM comment (should consume rest of line) */
int test_lexer_rem() {
    size_t count;
    Token *tokens = lexer_tokenize_all("REM THIS IS A COMMENT", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(count, 3);  /* REM, STRING (comment text), EOF */
    ASSERT_EQ(tokens[0].type, TOKEN_REM);
    ASSERT_EQ(tokens[1].type, TOKEN_STRING);
    ASSERT_STR_EQ(tokens[1].value.string, " THIS IS A COMMENT");

    tokens_free(tokens, count);
    return 0;
}

/* Test: Built-in math functions */
int test_lexer_math_functions() {
    size_t count;
    Token *tokens = lexer_tokenize_all("SIN COS ATN SQR INT ABS", &count);

    ASSERT_NOT_NULL(tokens);
    ASSERT_EQ(tokens[0].type, TOKEN_SIN);
    ASSERT_EQ(tokens[1].type, TOKEN_COS);
    ASSERT_EQ(tokens[2].type, TOKEN_ATN);
    ASSERT_EQ(tokens[3].type, TOKEN_SQR);
    ASSERT_EQ(tokens[4].type, TOKEN_INT);
    ASSERT_EQ(tokens[5].type, TOKEN_ABS);

    tokens_free(tokens, count);
    return 0;
}

int main() {
    printf("\n=== LEXER TESTS ===\n\n");

    RUN_TEST(test_lexer_number);
    RUN_TEST(test_lexer_float);
    RUN_TEST(test_lexer_print_keyword);
    RUN_TEST(test_lexer_case_insensitive);
    RUN_TEST(test_lexer_string);
    RUN_TEST(test_lexer_identifier);
    RUN_TEST(test_lexer_string_variable);
    RUN_TEST(test_lexer_operators);
    RUN_TEST(test_lexer_basic_line);
    RUN_TEST(test_lexer_let_statement);
    RUN_TEST(test_lexer_expression);
    RUN_TEST(test_lexer_graphics_commands);
    RUN_TEST(test_lexer_sound_memory);
    RUN_TEST(test_lexer_colon);
    RUN_TEST(test_lexer_rem);
    RUN_TEST(test_lexer_math_functions);

    TEST_SUMMARY();
}
