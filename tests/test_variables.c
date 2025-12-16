#include <stdio.h>
#include <stdlib.h>
#include "test_framework.h"
#include "../variables.h"

static int total = 0;
static int passed = 0;
static int failed = 0;

/* Test: Create and destroy variables */
int test_variables_create() {
    Variables *vars = variables_create();
    ASSERT_NOT_NULL(vars);
    variables_free(vars);
    return 0;
}

/* Test: Set and get numeric variable */
int test_variables_set_get_number() {
    Variables *vars = variables_create();
    variables_set_number(vars, "A", 42.0);
    double value = variables_get_number(vars, "A");
    ASSERT_DOUBLE_EQ(value, 42.0);
    variables_free(vars);
    return 0;
}

/* Test: Set and get string variable */
int test_variables_set_get_string() {
    Variables *vars = variables_create();
    variables_set_string(vars, "A$", "HELLO");
    const char *value = variables_get_string(vars, "A$");
    ASSERT_STR_EQ(value, "HELLO");
    variables_free(vars);
    return 0;
}

/* Test: Uninitialized numeric variable returns 0 */
int test_variables_uninitialized_number() {
    Variables *vars = variables_create();
    double value = variables_get_number(vars, "B");
    ASSERT_DOUBLE_EQ(value, 0.0);
    variables_free(vars);
    return 0;
}

/* Test: Uninitialized string variable returns empty string */
int test_variables_uninitialized_string() {
    Variables *vars = variables_create();
    const char *value = variables_get_string(vars, "B$");
    ASSERT_STR_EQ(value, "");
    variables_free(vars);
    return 0;
}

/* Test: Update existing variable */
int test_variables_update() {
    Variables *vars = variables_create();
    variables_set_number(vars, "A", 10.0);
    variables_set_number(vars, "A", 20.0);
    double value = variables_get_number(vars, "A");
    ASSERT_DOUBLE_EQ(value, 20.0);
    variables_free(vars);
    return 0;
}

/* Test: Multiple variables */
int test_variables_multiple() {
    Variables *vars = variables_create();
    variables_set_number(vars, "A", 10.0);
    variables_set_number(vars, "B", 20.0);
    variables_set_number(vars, "C", 30.0);

    ASSERT_DOUBLE_EQ(variables_get_number(vars, "A"), 10.0);
    ASSERT_DOUBLE_EQ(variables_get_number(vars, "B"), 20.0);
    ASSERT_DOUBLE_EQ(variables_get_number(vars, "C"), 30.0);

    variables_free(vars);
    return 0;
}

/* Test: Variable exists check */
int test_variables_exists() {
    Variables *vars = variables_create();
    variables_set_number(vars, "A", 42.0);

    ASSERT(variables_exists(vars, "A") == 1);
    ASSERT(variables_exists(vars, "B") == 0);

    variables_free(vars);
    return 0;
}

/* Test: Numeric and string variables with same base name */
int test_variables_types() {
    Variables *vars = variables_create();
    variables_set_number(vars, "A", 42.0);
    variables_set_string(vars, "A$", "HELLO");

    ASSERT_DOUBLE_EQ(variables_get_number(vars, "A"), 42.0);
    ASSERT_STR_EQ(variables_get_string(vars, "A$"), "HELLO");

    variables_free(vars);
    return 0;
}

int main() {
    printf("\n=== VARIABLES TESTS ===\n\n");

    RUN_TEST(test_variables_create);
    RUN_TEST(test_variables_set_get_number);
    RUN_TEST(test_variables_set_get_string);
    RUN_TEST(test_variables_uninitialized_number);
    RUN_TEST(test_variables_uninitialized_string);
    RUN_TEST(test_variables_update);
    RUN_TEST(test_variables_multiple);
    RUN_TEST(test_variables_exists);
    RUN_TEST(test_variables_types);

    TEST_SUMMARY();
}
