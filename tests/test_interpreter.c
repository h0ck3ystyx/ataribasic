#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "test_framework.h"
#include "../interpreter.h"

static int total = 0;
static int passed = 0;
static int failed = 0;

/* Test: Create and destroy interpreter */
int test_interpreter_create() {
    Interpreter *interp = interpreter_create();
    ASSERT_NOT_NULL(interp);
    interpreter_free(interp);
    return 0;
}

/* Test: Add lines to program */
int test_interpreter_add_lines() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "PRINT \"HELLO\"");
    interpreter_add_line(interp, 20, "PRINT \"WORLD\"");

    ASSERT_NOT_NULL(interp->program);
    ASSERT_EQ(interp->program->line_number, 10);
    ASSERT_NOT_NULL(interp->program->next);
    ASSERT_EQ(interp->program->next->line_number, 20);

    interpreter_free(interp);
    return 0;
}

/* Test: Lines are stored in sorted order */
int test_interpreter_sorted_lines() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 30, "PRINT \"C\"");
    interpreter_add_line(interp, 10, "PRINT \"A\"");
    interpreter_add_line(interp, 20, "PRINT \"B\"");

    ProgramLine *line = interp->program;
    ASSERT_EQ(line->line_number, 10);
    line = line->next;
    ASSERT_EQ(line->line_number, 20);
    line = line->next;
    ASSERT_EQ(line->line_number, 30);

    interpreter_free(interp);
    return 0;
}

/* Test: Simple PRINT execution */
int test_interpreter_print() {
    Interpreter *interp = interpreter_create();

    /* Redirect stdout to capture output */
    printf("Output: ");
    fflush(stdout);

    interpreter_execute_line(interp, "PRINT \"HELLO\"");

    interpreter_free(interp);
    return 0;
}

/* Test: LET and PRINT variable */
int test_interpreter_let_print() {
    Interpreter *interp = interpreter_create();

    printf("Output: ");
    fflush(stdout);

    interpreter_execute_line(interp, "LET A=42");
    interpreter_execute_line(interp, "PRINT A");

    interpreter_free(interp);
    return 0;
}

/* Test: Expression in LET */
int test_interpreter_let_expression() {
    Interpreter *interp = interpreter_create();

    interpreter_execute_line(interp, "LET A=10");
    interpreter_execute_line(interp, "LET B=20");
    interpreter_execute_line(interp, "LET C=A+B");

    double c = variables_get_number(interp->vars, "C");
    ASSERT_DOUBLE_EQ(c, 30.0);

    interpreter_free(interp);
    return 0;
}

/* Test: Run a simple program */
int test_interpreter_run_program() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET A=5");
    interpreter_add_line(interp, 20, "LET B=10");
    interpreter_add_line(interp, 30, "LET C=A+B");

    printf("Running program:\n");
    interpreter_run(interp);

    double c = variables_get_number(interp->vars, "C");
    ASSERT_DOUBLE_EQ(c, 15.0);

    interpreter_free(interp);
    return 0;
}

/* Test: GOTO statement */
int test_interpreter_goto() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET A=1");
    interpreter_add_line(interp, 20, "GOTO 40");
    interpreter_add_line(interp, 30, "LET A=99");  /* Should be skipped */
    interpreter_add_line(interp, 40, "LET B=2");

    interpreter_run(interp);

    double a = variables_get_number(interp->vars, "A");
    double b = variables_get_number(interp->vars, "B");

    ASSERT_DOUBLE_EQ(a, 1.0);   /* A should be 1, not 99 */
    ASSERT_DOUBLE_EQ(b, 2.0);

    interpreter_free(interp);
    return 0;
}

/* Test: END statement */
int test_interpreter_end() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET A=1");
    interpreter_add_line(interp, 20, "END");
    interpreter_add_line(interp, 30, "LET A=99");  /* Should not execute */

    interpreter_run(interp);

    double a = variables_get_number(interp->vars, "A");
    ASSERT_DOUBLE_EQ(a, 1.0);   /* A should be 1, not 99 */

    interpreter_free(interp);
    return 0;
}

/* Test: Multiple statements per line (colon separator) */
int test_interpreter_multiple_statements() {
    Interpreter *interp = interpreter_create();

    interpreter_execute_line(interp, "A=1:B=2:C=A+B");

    double a = variables_get_number(interp->vars, "A");
    double b = variables_get_number(interp->vars, "B");
    double c = variables_get_number(interp->vars, "C");

    ASSERT_DOUBLE_EQ(a, 1.0);
    ASSERT_DOUBLE_EQ(b, 2.0);
    ASSERT_DOUBLE_EQ(c, 3.0);

    interpreter_free(interp);
    return 0;
}

/* Test: REM is ignored */
int test_interpreter_rem() {
    Interpreter *interp = interpreter_create();

    interpreter_execute_line(interp, "REM THIS IS A COMMENT");
    interpreter_execute_line(interp, "A=42:REM SET A TO 42");

    double a = variables_get_number(interp->vars, "A");
    ASSERT_DOUBLE_EQ(a, 42.0);

    interpreter_free(interp);
    return 0;
}

/* Test: Simple FOR/NEXT loop */
int test_interpreter_for_next() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET S=0");
    interpreter_add_line(interp, 20, "FOR I=1 TO 5");
    interpreter_add_line(interp, 30, "LET S=S+I");
    interpreter_add_line(interp, 40, "NEXT I");
    interpreter_add_line(interp, 50, "REM S should be 1+2+3+4+5=15");

    interpreter_run(interp);

    double s = variables_get_number(interp->vars, "S");
    ASSERT_DOUBLE_EQ(s, 15.0);  /* 1+2+3+4+5 = 15 */

    interpreter_free(interp);
    return 0;
}

/* Test: FOR/NEXT with STEP */
int test_interpreter_for_step() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET S=0");
    interpreter_add_line(interp, 20, "FOR I=0 TO 10 STEP 2");
    interpreter_add_line(interp, 30, "LET S=S+I");
    interpreter_add_line(interp, 40, "NEXT I");

    interpreter_run(interp);

    double s = variables_get_number(interp->vars, "S");
    ASSERT_DOUBLE_EQ(s, 30.0);  /* 0+2+4+6+8+10 = 30 */

    interpreter_free(interp);
    return 0;
}

/* Test: FOR/NEXT counting down */
int test_interpreter_for_negative_step() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET S=0");
    interpreter_add_line(interp, 20, "FOR I=10 TO 1 STEP -1");
    interpreter_add_line(interp, 30, "LET S=S+I");
    interpreter_add_line(interp, 40, "NEXT I");

    interpreter_run(interp);

    double s = variables_get_number(interp->vars, "S");
    ASSERT_DOUBLE_EQ(s, 55.0);  /* 10+9+8+...+1 = 55 */

    interpreter_free(interp);
    return 0;
}

/* Test: GOSUB/RETURN */
int test_interpreter_gosub_return() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET A=1");
    interpreter_add_line(interp, 20, "GOSUB 100");
    interpreter_add_line(interp, 30, "LET A=A+10");
    interpreter_add_line(interp, 40, "END");
    interpreter_add_line(interp, 100, "LET A=A*2");
    interpreter_add_line(interp, 110, "RETURN");

    interpreter_run(interp);

    double a = variables_get_number(interp->vars, "A");
    ASSERT_DOUBLE_EQ(a, 12.0);  /* (1*2)+10 = 12 */

    interpreter_free(interp);
    return 0;
}

/* Test: Nested GOSUB */
int test_interpreter_nested_gosub() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "LET X=1");
    interpreter_add_line(interp, 20, "GOSUB 100");
    interpreter_add_line(interp, 30, "END");
    interpreter_add_line(interp, 100, "LET X=X+1");
    interpreter_add_line(interp, 110, "GOSUB 200");
    interpreter_add_line(interp, 120, "LET X=X+1");
    interpreter_add_line(interp, 130, "RETURN");
    interpreter_add_line(interp, 200, "LET X=X*10");
    interpreter_add_line(interp, 210, "RETURN");

    interpreter_run(interp);

    double x = variables_get_number(interp->vars, "X");
    ASSERT_DOUBLE_EQ(x, 21.0);  /* ((1+1)*10)+1 = 21 */

    interpreter_free(interp);
    return 0;
}

/* Test: INPUT number variable */
int test_interpreter_input_number() {
    Interpreter *interp = interpreter_create();

    /* Create a temporary file with test input */
    FILE *input_file = tmpfile();
    fprintf(input_file, "42\n");
    rewind(input_file);

    /* Redirect stdin to our test input */
    FILE *original_stdin = stdin;
    stdin = input_file;

    interpreter_execute_line(interp, "INPUT A");

    /* Restore stdin */
    stdin = original_stdin;
    fclose(input_file);

    double a = variables_get_number(interp->vars, "A");
    ASSERT_DOUBLE_EQ(a, 42.0);

    interpreter_free(interp);
    return 0;
}

/* Test: INPUT string variable */
int test_interpreter_input_string() {
    Interpreter *interp = interpreter_create();

    /* Create a temporary file with test input */
    FILE *input_file = tmpfile();
    fprintf(input_file, "HELLO\n");
    rewind(input_file);

    /* Redirect stdin to our test input */
    FILE *original_stdin = stdin;
    stdin = input_file;

    interpreter_execute_line(interp, "INPUT A$");

    /* Restore stdin */
    stdin = original_stdin;
    fclose(input_file);

    const char *a = variables_get_string(interp->vars, "A$");
    ASSERT_STR_EQ(a, "HELLO");

    interpreter_free(interp);
    return 0;
}

/* Test: DIM numeric array */
int test_interpreter_dim_array() {
    Interpreter *interp = interpreter_create();

    interpreter_execute_line(interp, "DIM A(5)");
    interpreter_execute_line(interp, "A(0)=10");
    interpreter_execute_line(interp, "A(3)=42");
    interpreter_execute_line(interp, "A(5)=99");

    /* Access array elements */
    interpreter_execute_line(interp, "X=A(0)");
    interpreter_execute_line(interp, "Y=A(3)");
    interpreter_execute_line(interp, "Z=A(5)");

    double x = variables_get_number(interp->vars, "X");
    double y = variables_get_number(interp->vars, "Y");
    double z = variables_get_number(interp->vars, "Z");

    ASSERT_DOUBLE_EQ(x, 10.0);
    ASSERT_DOUBLE_EQ(y, 42.0);
    ASSERT_DOUBLE_EQ(z, 99.0);

    interpreter_free(interp);
    return 0;
}

/* Test: Array in FOR loop */
int test_interpreter_array_for_loop() {
    Interpreter *interp = interpreter_create();

    interpreter_add_line(interp, 10, "DIM A(10)");
    interpreter_add_line(interp, 20, "FOR I=0 TO 10");
    interpreter_add_line(interp, 30, "A(I)=I*2");
    interpreter_add_line(interp, 40, "NEXT I");
    interpreter_add_line(interp, 50, "S=A(5)+A(10)");

    interpreter_run(interp);

    double s = variables_get_number(interp->vars, "S");
    ASSERT_DOUBLE_EQ(s, 30.0);  /* 5*2 + 10*2 = 10 + 20 = 30 */

    interpreter_free(interp);
    return 0;
}

int main() {
    printf("\n=== INTERPRETER TESTS ===\n\n");

    RUN_TEST(test_interpreter_create);
    RUN_TEST(test_interpreter_add_lines);
    RUN_TEST(test_interpreter_sorted_lines);
    RUN_TEST(test_interpreter_print);
    RUN_TEST(test_interpreter_let_print);
    RUN_TEST(test_interpreter_let_expression);
    RUN_TEST(test_interpreter_run_program);
    RUN_TEST(test_interpreter_goto);
    RUN_TEST(test_interpreter_end);
    RUN_TEST(test_interpreter_multiple_statements);
    RUN_TEST(test_interpreter_rem);
    RUN_TEST(test_interpreter_for_next);
    RUN_TEST(test_interpreter_for_step);
    RUN_TEST(test_interpreter_for_negative_step);
    RUN_TEST(test_interpreter_gosub_return);
    RUN_TEST(test_interpreter_nested_gosub);
    RUN_TEST(test_interpreter_input_number);
    RUN_TEST(test_interpreter_input_string);
    RUN_TEST(test_interpreter_dim_array);
    RUN_TEST(test_interpreter_array_for_loop);

    TEST_SUMMARY();
}
