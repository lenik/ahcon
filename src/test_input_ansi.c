#define _POSIX_C_SOURCE 200809L
#include "test_framework.h"
#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

/* Mock stdin for testing input functions */
static int stdin_pipe[2];
static FILE* original_stdin;

static void setup_input_mock(const char* input_data) {
    original_stdin = stdin;
    
    if (pipe(stdin_pipe) == -1) {
        perror("pipe");
        exit(1);
    }
    
    /* Write test data to pipe */
    write(stdin_pipe[1], input_data, strlen(input_data));
    close(stdin_pipe[1]);
    
    /* Redirect stdin to read from pipe */
    stdin = fdopen(stdin_pipe[0], "r");
    if (!stdin) {
        perror("fdopen");
        exit(1);
    }
}

static void teardown_input_mock(void) {
    fclose(stdin);
    close(stdin_pipe[0]);
    stdin = original_stdin;
}

static void test_input_init_shutdown(void) {
    TEST_START("input_init_shutdown");
    
    /* Test basic init/shutdown cycle */
    input_init();
    input_shutdown();
    
    TEST_END();
}

static void test_input_get_key(void) {
    TEST_START("input_get_key");
    
    setup_input_mock("A");
    input_init();
    
    char key = input_get_key();
    ASSERT_EQ('A', key);
    
    input_shutdown();
    teardown_input_mock();
    
    TEST_END();
}

static void test_input_get_line(void) {
    TEST_START("input_get_line");
    
    const char* test_input = "Hello World\n";
    setup_input_mock(test_input);
    input_init();
    
    char buffer[256];
    int result = input_get_line(buffer, sizeof(buffer));
    
    ASSERT_TRUE(result > 0);
    /* Remove trailing newline for comparison if present */
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') {
        buffer[len-1] = '\0';
    }
    ASSERT_STR_EQ("Hello World", buffer);
    
    input_shutdown();
    teardown_input_mock();
    
    TEST_END();
}

static void test_input_get_line_buffer_limit(void) {
    TEST_START("input_get_line_buffer_limit");
    
    const char* test_input = "This is a very long line that should be truncated\n";
    setup_input_mock(test_input);
    input_init();
    
    char buffer[10];
    int result = input_get_line(buffer, sizeof(buffer));
    
    ASSERT_TRUE(result > 0);
    ASSERT_TRUE(strlen(buffer) < sizeof(buffer));
    
    input_shutdown();
    teardown_input_mock();
    
    TEST_END();
}

static void test_input_key_available(void) {
    TEST_START("input_key_available");
    
    setup_input_mock("X");
    input_init();
    
    /* Note: This test may be platform-dependent */
    int available = input_key_available();
    ASSERT_TRUE(available >= 0); /* Should return 0 or 1 */
    
    input_shutdown();
    teardown_input_mock();
    
    TEST_END();
}

static void test_input_set_echo(void) {
    TEST_START("input_set_echo");
    
    input_init();
    
    /* Test echo on/off - these should not crash */
    input_set_echo(0);
    input_set_echo(1);
    
    input_shutdown();
    
    TEST_END();
}

static void test_input_flush(void) {
    TEST_START("input_flush");
    
    setup_input_mock("ABC");
    input_init();
    
    /* Flush should not crash */
    input_flush();
    
    input_shutdown();
    teardown_input_mock();
    
    TEST_END();
}

static void test_input_set_raw_mode(void) {
    TEST_START("input_set_raw_mode");
    
    input_init();
    
    /* Test raw mode on/off - these should not crash */
    input_set_raw_mode(1);
    input_set_raw_mode(0);
    
    input_shutdown();
    
    TEST_END();
}

static void test_input_set_timeout(void) {
    TEST_START("input_set_timeout");
    
    input_init();
    
    /* Test timeout setting - should not crash */
    input_set_timeout(1000); /* 1 second */
    input_set_timeout(0);    /* No timeout */
    
    input_shutdown();
    
    TEST_END();
}

static void test_input_get_stats(void) {
    TEST_START("input_get_stats");
    
    input_init();
    
    long chars_read = 0, lines_read = 0;
    input_get_stats(&chars_read, &lines_read);
    
    /* Stats should be non-negative */
    ASSERT_TRUE(chars_read >= 0);
    ASSERT_TRUE(lines_read >= 0);
    
    input_shutdown();
    
    TEST_END();
}

void register_input_ansi_tests(void) {
    register_test("input_init_shutdown", test_input_init_shutdown);
    register_test("input_get_key", test_input_get_key);
    register_test("input_get_line", test_input_get_line);
    register_test("input_get_line_buffer_limit", test_input_get_line_buffer_limit);
    register_test("input_key_available", test_input_key_available);
    register_test("input_set_echo", test_input_set_echo);
    register_test("input_flush", test_input_flush);
    register_test("input_set_raw_mode", test_input_set_raw_mode);
    register_test("input_set_timeout", test_input_set_timeout);
    register_test("input_get_stats", test_input_get_stats);
}
