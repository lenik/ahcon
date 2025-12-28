#include "test_framework.h"
#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Test string input driver functionality */

static void test_string_input_init_shutdown(void) {
    TEST_START("string_input_init_shutdown");
    
    /* Test basic init/shutdown cycle */
    input_init();
    input_shutdown();
    
    TEST_END();
}

static void test_string_input_get_key(void) {
    TEST_START("string_input_get_key");
    
    input_init();
    
    /* String input should handle key requests gracefully */
    char key = input_get_key();
    ASSERT_TRUE(key >= 0); /* Should return valid character or 0 */
    
    input_shutdown();
    
    TEST_END();
}

static void test_string_input_get_line(void) {
    TEST_START("string_input_get_line");
    
    input_init();
    
    char buffer[256];
    int result = input_get_line(buffer, sizeof(buffer));
    
    /* Should return valid result */
    ASSERT_TRUE(result >= -1);
    
    if (result > 0) {
        ASSERT_TRUE(strlen(buffer) < sizeof(buffer));
    }
    
    input_shutdown();
    
    TEST_END();
}

static void test_string_input_key_available(void) {
    TEST_START("string_input_key_available");
    
    input_init();
    
    int available = input_key_available();
    ASSERT_TRUE(available >= 0); /* Should return 0 or 1 */
    
    input_shutdown();
    
    TEST_END();
}

static void test_string_input_set_echo(void) {
    TEST_START("string_input_set_echo");
    
    input_init();
    
    /* Echo setting should not crash */
    input_set_echo(0);
    input_set_echo(1);
    
    input_shutdown();
    
    TEST_END();
}

static void test_string_input_flush(void) {
    TEST_START("string_input_flush");
    
    input_init();
    
    /* Flush should not crash */
    input_flush();
    
    input_shutdown();
    
    TEST_END();
}

static void test_string_input_timeout(void) {
    TEST_START("string_input_timeout");
    
    input_init();
    
    /* Timeout operations should not crash */
    input_set_timeout(1000);
    int result = input_get_key_timeout(100);
    ASSERT_TRUE(result >= -1);
    
    input_shutdown();
    
    TEST_END();
}

static void test_string_input_stats(void) {
    TEST_START("string_input_stats");
    
    input_init();
    
    long chars_read = 0, lines_read = 0;
    input_get_stats(&chars_read, &lines_read);
    
    ASSERT_TRUE(chars_read >= 0);
    ASSERT_TRUE(lines_read >= 0);
    
    input_shutdown();
    
    TEST_END();
}

void register_input_string_tests(void) {
    register_test("string_input_init_shutdown", test_string_input_init_shutdown);
    register_test("string_input_get_key", test_string_input_get_key);
    register_test("string_input_get_line", test_string_input_get_line);
    register_test("string_input_key_available", test_string_input_key_available);
    register_test("string_input_set_echo", test_string_input_set_echo);
    register_test("string_input_flush", test_string_input_flush);
    register_test("string_input_timeout", test_string_input_timeout);
    register_test("string_input_stats", test_string_input_stats);
}
