#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <string.h>
#include <math.h>

/* Simple test framework for unit testing */

#define ASSERT(cond) do { \
    if (!(cond)) { \
        printf("  FAIL: %s:%d - Assertion failed: %s\n", __FILE__, __LINE__, #cond); \
        return 1; \
    } \
} while(0)

#define ASSERT_EQ(a, b) do { \
    if ((a) != (b)) { \
        printf("  FAIL: %s:%d - Expected %d, got %d\n", __FILE__, __LINE__, (int)(b), (int)(a)); \
        return 1; \
    } \
} while(0)

#define ASSERT_DOUBLE_EQ(a, b) do { \
    if (fabs((a) - (b)) > 0.0001) { \
        printf("  FAIL: %s:%d - Expected %f, got %f\n", __FILE__, __LINE__, (double)(b), (double)(a)); \
        return 1; \
    } \
} while(0)

#define ASSERT_STR_EQ(a, b) do { \
    if (strcmp((a), (b)) != 0) { \
        printf("  FAIL: %s:%d - Expected '%s', got '%s'\n", __FILE__, __LINE__, (b), (a)); \
        return 1; \
    } \
} while(0)

#define ASSERT_NULL(ptr) do { \
    if ((ptr) != NULL) { \
        printf("  FAIL: %s:%d - Expected NULL, got non-NULL\n", __FILE__, __LINE__); \
        return 1; \
    } \
} while(0)

#define ASSERT_NOT_NULL(ptr) do { \
    if ((ptr) == NULL) { \
        printf("  FAIL: %s:%d - Expected non-NULL, got NULL\n", __FILE__, __LINE__); \
        return 1; \
    } \
} while(0)

#define RUN_TEST(test) do { \
    printf("Running %s... ", #test); \
    fflush(stdout); \
    if (test() == 0) { \
        printf("PASS\n"); \
        passed++; \
    } else { \
        failed++; \
    } \
    total++; \
} while(0)

#define TEST_SUMMARY() do { \
    printf("\n========================================\n"); \
    printf("Tests run: %d\n", total); \
    printf("Passed: %d\n", passed); \
    printf("Failed: %d\n", failed); \
    printf("========================================\n"); \
    return (failed == 0) ? 0 : 1; \
} while(0)

#endif /* TEST_FRAMEWORK_H */
