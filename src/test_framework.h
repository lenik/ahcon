#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

/* Test framework macros and utilities */
#define TEST_SUITE_MAX_TESTS 1000
#define TEST_NAME_MAX_LENGTH 256

/* Global test counters */
extern int test_count;
extern int test_passed;
extern int test_failed;
extern char current_test_name[TEST_NAME_MAX_LENGTH];

/* Test result tracking */
typedef struct {
    char name[TEST_NAME_MAX_LENGTH];
    int passed;
    char error_msg[512];
} test_result_t;

extern test_result_t test_results[TEST_SUITE_MAX_TESTS];

/* Test macros */
#define TEST_START(name) \
    do { \
        strncpy(current_test_name, name, TEST_NAME_MAX_LENGTH - 1); \
        current_test_name[TEST_NAME_MAX_LENGTH - 1] = '\0'; \
        printf("Running test: %s\n", name); \
    } while(0)

#define TEST_END() \
    do { \
        strncpy(test_results[test_count].name, current_test_name, TEST_NAME_MAX_LENGTH); \
        test_results[test_count].passed = 1; \
        test_results[test_count].error_msg[0] = '\0'; \
        test_count++; \
        test_passed++; \
        printf("  PASSED\n"); \
    } while(0)

#define TEST_FAIL(msg) \
    do { \
        strncpy(test_results[test_count].name, current_test_name, TEST_NAME_MAX_LENGTH); \
        test_results[test_count].passed = 0; \
        strncpy(test_results[test_count].error_msg, msg, 511); \
        test_results[test_count].error_msg[511] = '\0'; \
        test_count++; \
        test_failed++; \
        printf("  FAILED: %s\n", msg); \
        return; \
    } while(0)

#define ASSERT_EQ(expected, actual) \
    do { \
        if ((expected) != (actual)) { \
            char msg[256]; \
            snprintf(msg, sizeof(msg), "Expected %d, got %d", (int)(expected), (int)(actual)); \
            TEST_FAIL(msg); \
        } \
    } while(0)

#define ASSERT_STR_EQ(expected, actual) \
    do { \
        if (strcmp((expected), (actual)) != 0) { \
            char msg[256]; \
            snprintf(msg, sizeof(msg), "Expected '%s', got '%s'", (expected), (actual)); \
            TEST_FAIL(msg); \
        } \
    } while(0)

#define ASSERT_NOT_NULL(ptr) \
    do { \
        if ((ptr) == NULL) { \
            TEST_FAIL("Expected non-NULL pointer"); \
        } \
    } while(0)

#define ASSERT_NULL(ptr) \
    do { \
        if ((ptr) != NULL) { \
            TEST_FAIL("Expected NULL pointer"); \
        } \
    } while(0)

#define ASSERT_TRUE(condition) \
    do { \
        if (!(condition)) { \
            TEST_FAIL("Expected condition to be true"); \
        } \
    } while(0)

#define ASSERT_FALSE(condition) \
    do { \
        if (condition) { \
            TEST_FAIL("Expected condition to be false"); \
        } \
    } while(0)

/* Test suite functions */
void test_init(void);
void test_summary(void);
int run_all_tests(void);

/* Test function prototype */
typedef void (*test_func_t)(void);

/* Test registration */
void register_test(const char* name, test_func_t func);

#endif /* TEST_FRAMEWORK_H */
