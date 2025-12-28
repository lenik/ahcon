#include "test_framework.h"
#include <stdio.h>
#include <stdlib.h>

/* External test registration functions */
extern void register_output_ansi_tests(void);
extern void register_input_ansi_tests(void);
extern void register_output_memory_tests(void);
extern void register_console_api_tests(void);

int main(int argc, char* argv[]) {
    printf("ahCon Test Suite\n");
    printf("================\n\n");
    
    /* Initialize test framework */
    test_init();
    
    /* Register test suites based on drivers or specific request */
    if (argc > 1) {
        /* Run specific test suite if specified */
        if (strcmp(argv[1], "output_ansi") == 0) {
            register_output_ansi_tests();
        } else if (strcmp(argv[1], "input_ansi") == 0) {
            register_input_ansi_tests();
        } else if (strcmp(argv[1], "output_memory") == 0) {
            register_output_memory_tests();
        } else if (strcmp(argv[1], "console_api") == 0) {
            register_console_api_tests();
        } else {
            printf("Unknown test suite: %s\n", argv[1]);
            printf("Available test suites: output_ansi, input_ansi, output_memory, console_api\n");
            return 1;
        }
    } else {
        /* Register tests based on compile-time driver selection */
        #ifdef OUTPUT_DRIVER_ANSI
            register_output_ansi_tests();
        #endif
        #ifdef OUTPUT_DRIVER_MEMORY
            register_output_memory_tests();
        #endif
        #ifdef INPUT_DRIVER_ANSI
            register_input_ansi_tests();
        #endif
        #ifdef INPUT_DRIVER_STRING
            /* String input tests are covered by input_string test file */
        #endif
        
        /* Always register console API tests */
        register_console_api_tests();
        
        /* Fallback: register all tests if no driver macros defined */
        #if !defined(OUTPUT_DRIVER_ANSI) && !defined(OUTPUT_DRIVER_MEMORY) && !defined(INPUT_DRIVER_ANSI) && !defined(INPUT_DRIVER_STRING)
            register_output_ansi_tests();
            register_input_ansi_tests();
            register_output_memory_tests();
        #endif
    }
    
    /* Run all registered tests */
    int result = run_all_tests();
    
    return result;
}
