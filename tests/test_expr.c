#include <stdio.h>
#include <stdlib.h>
#include "test_framework.h"
#include "../expr.h"
#include "../variables.h"
#include "../lexer.h"

static int total = 0;
static int passed = 0;
static int failed = 0;

/* Test: Simple number */
int test_expr_number() {
    ExprResult result = expr_eval_string("42", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 42.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Addition */
int test_expr_addition() {
    ExprResult result = expr_eval_string("2+3", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 5.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Subtraction */
int test_expr_subtraction() {
    ExprResult result = expr_eval_string("10-3", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 7.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Multiplication */
int test_expr_multiplication() {
    ExprResult result = expr_eval_string("4*5", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 20.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Division */
int test_expr_division() {
    ExprResult result = expr_eval_string("20/4", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 5.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Operator precedence (multiplication before addition) */
int test_expr_precedence() {
    ExprResult result = expr_eval_string("2+3*4", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 14.0);  /* 2+(3*4) = 14, not (2+3)*4 = 20 */
    expr_result_free(&result);
    return 0;
}

/* Test: Parentheses override precedence */
int test_expr_parentheses() {
    ExprResult result = expr_eval_string("(2+3)*4", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 20.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Nested parentheses */
int test_expr_nested_parens() {
    ExprResult result = expr_eval_string("((2+3)*4)/2", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 10.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Power operator */
int test_expr_power() {
    ExprResult result = expr_eval_string("2^3", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 8.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Power precedence (higher than multiplication) */
int test_expr_power_precedence() {
    ExprResult result = expr_eval_string("2*3^2", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 18.0);  /* 2*(3^2) = 18, not (2*3)^2 = 36 */
    expr_result_free(&result);
    return 0;
}

/* Test: Negative numbers */
int test_expr_negative() {
    ExprResult result = expr_eval_string("5-10", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, -5.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Complex expression */
int test_expr_complex() {
    ExprResult result = expr_eval_string("(10+5)*2-8/4", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 28.0);  /* (10+5)*2-8/4 = 15*2-2 = 30-2 = 28 */
    expr_result_free(&result);
    return 0;
}

/* Test: Expression with spaces */
int test_expr_with_spaces() {
    ExprResult result = expr_eval_string("2 + 3 * 4", NULL);
    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 14.0);
    expr_result_free(&result);
    return 0;
}

/* Test: Variables in expressions */
int test_expr_with_variables() {
    Variables *vars = variables_create();
    variables_set_number(vars, "A", 10.0);
    variables_set_number(vars, "B", 5.0);

    size_t count;
    Token *tokens = lexer_tokenize_all("A+B", &count);
    size_t pos = 0;
    ExprResult result = expr_eval(tokens, count, &pos, vars, NULL);

    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 15.0);

    expr_result_free(&result);
    tokens_free(tokens, count);
    variables_free(vars);
    return 0;
}

/* Test: Complex expression with variables */
int test_expr_complex_variables() {
    Variables *vars = variables_create();
    variables_set_number(vars, "X", 3.0);
    variables_set_number(vars, "Y", 4.0);

    size_t count;
    Token *tokens = lexer_tokenize_all("X*X+Y*Y", &count);  /* 3*3+4*4 = 25 */
    size_t pos = 0;
    ExprResult result = expr_eval(tokens, count, &pos, vars, NULL);

    ASSERT_EQ(result.type, EXPR_NUMBER);
    ASSERT_DOUBLE_EQ(result.value.number, 25.0);

    expr_result_free(&result);
    tokens_free(tokens, count);
    variables_free(vars);
    return 0;
}

int main() {
    printf("\n=== EXPRESSION EVALUATOR TESTS ===\n\n");

    RUN_TEST(test_expr_number);
    RUN_TEST(test_expr_addition);
    RUN_TEST(test_expr_subtraction);
    RUN_TEST(test_expr_multiplication);
    RUN_TEST(test_expr_division);
    RUN_TEST(test_expr_precedence);
    RUN_TEST(test_expr_parentheses);
    RUN_TEST(test_expr_nested_parens);
    RUN_TEST(test_expr_power);
    RUN_TEST(test_expr_power_precedence);
    RUN_TEST(test_expr_negative);
    RUN_TEST(test_expr_complex);
    RUN_TEST(test_expr_with_spaces);
    RUN_TEST(test_expr_with_variables);
    RUN_TEST(test_expr_complex_variables);

    TEST_SUMMARY();
}
