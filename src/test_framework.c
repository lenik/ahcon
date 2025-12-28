#include "test_framework.h"

/* Global test state */
int test_count = 0;
int test_passed = 0;
int test_failed = 0;
char current_test_name[TEST_NAME_MAX_LENGTH];
test_result_t test_results[TEST_SUITE_MAX_TESTS];

/* Test registry */
typedef struct {
    char name[TEST_NAME_MAX_LENGTH];
    test_func_t func;
} test_entry_t;

static test_entry_t test_registry[TEST_SUITE_MAX_TESTS];
static int registered_test_count = 0;

void test_init(void) {
    test_count = 0;
    test_passed = 0;
    test_failed = 0;
    registered_test_count = 0;
    memset(current_test_name, 0, sizeof(current_test_name));
    memset(test_results, 0, sizeof(test_results));
    memset(test_registry, 0, sizeof(test_registry));
}

void register_test(const char* name, test_func_t func) {
    if (registered_test_count >= TEST_SUITE_MAX_TESTS) {
        printf("Error: Too many tests registered\n");
        return;
    }
    
    strncpy(test_registry[registered_test_count].name, name, TEST_NAME_MAX_LENGTH - 1);
    test_registry[registered_test_count].name[TEST_NAME_MAX_LENGTH - 1] = '\0';
    test_registry[registered_test_count].func = func;
    registered_test_count++;
}

int run_all_tests(void) {
    printf("Running %d tests...\n\n", registered_test_count);
    
    for (int i = 0; i < registered_test_count; i++) {
        test_registry[i].func();
    }
    
    test_summary();
    return test_failed == 0 ? 0 : 1;
}

void test_summary(void) {
    printf("\n" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "\n");
    printf("TEST SUMMARY\n");
    printf("=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "\n");
    printf("Total tests: %d\n", test_count);
    printf("Passed: %d\n", test_passed);
    printf("Failed: %d\n", test_failed);
    
    if (test_failed > 0) {
        printf("\nFailed tests:\n");
        for (int i = 0; i < test_count; i++) {
            if (!test_results[i].passed) {
                printf("  - %s: %s\n", test_results[i].name, test_results[i].error_msg);
            }
        }
    }
    
    printf("\nResult: %s\n", test_failed == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED");
    printf("=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "\n");
}
