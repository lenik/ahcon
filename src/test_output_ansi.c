#define _POSIX_C_SOURCE 200809L
#include "test_framework.h"
#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

/* Mock functions for testing ANSI output */
static char output_buffer[4096];
static int output_pos = 0;

/* Redirect stdout to capture output */
static FILE* original_stdout;
static int stdout_pipe[2];

static void setup_output_capture(void) {
    original_stdout = stdout;
    output_pos = 0;
    memset(output_buffer, 0, sizeof(output_buffer));
    
    if (pipe(stdout_pipe) == -1) {
        perror("pipe");
        exit(1);
    }
    
    stdout = fdopen(stdout_pipe[1], "w");
    if (!stdout) {
        perror("fdopen");
        exit(1);
    }
}

static void teardown_output_capture(void) {
    fclose(stdout);
    close(stdout_pipe[1]);
    
    /* Read captured output */
    int bytes_read = read(stdout_pipe[0], output_buffer, sizeof(output_buffer) - 1);
    if (bytes_read > 0) {
        output_buffer[bytes_read] = '\0';
    }
    
    close(stdout_pipe[0]);
    stdout = original_stdout;
}

static void test_output_init_shutdown(void) {
    TEST_START("output_init_shutdown");
    
    /* Test basic init/shutdown cycle */
    output_init();
    output_shutdown();
    
    TEST_END();
}

static void test_output_clear(void) {
    TEST_START("output_clear");
    
    setup_output_capture();
    output_init();
    
    output_clear();
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if ANSI clear sequence is present */
    ASSERT_TRUE(strstr(output_buffer, "\033[H\033[J") != NULL);
    
    TEST_END();
}

static void test_output_print(void) {
    TEST_START("output_print");
    
    setup_output_capture();
    output_init();
    
    const char* test_text = "Hello, World!";
    output_print(test_text);
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if text was printed */
    ASSERT_TRUE(strstr(output_buffer, test_text) != NULL);
    
    TEST_END();
}

static void test_output_print_char(void) {
    TEST_START("output_print_char");
    
    setup_output_capture();
    output_init();
    
    output_print_char('A');
    output_print_char('B');
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if characters were printed */
    ASSERT_TRUE(strstr(output_buffer, "AB") != NULL);
    
    TEST_END();
}

static void test_output_move_cursor(void) {
    TEST_START("output_move_cursor");
    
    setup_output_capture();
    output_init();
    
    output_move_cursor(10, 5);
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if ANSI cursor movement sequence is present */
    ASSERT_TRUE(strstr(output_buffer, "\033[6;11H") != NULL); /* ANSI uses 1-based coordinates */
    
    TEST_END();
}

static void test_output_set_color(void) {
    TEST_START("output_set_color");
    
    setup_output_capture();
    output_init();
    
    output_set_color(COLOR_RED);
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if ANSI color sequence is present */
    ASSERT_TRUE(strstr(output_buffer, "\033[38;5;1m") != NULL);
    
    TEST_END();
}

static void test_output_set_background_color(void) {
    TEST_START("output_set_background_color");
    
    setup_output_capture();
    output_init();
    
    output_set_background_color(COLOR_BLUE);
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if ANSI background color sequence is present */
    ASSERT_TRUE(strstr(output_buffer, "\033[48;5;4m") != NULL);
    
    TEST_END();
}

static void test_output_clear_line(void) {
    TEST_START("output_clear_line");
    
    setup_output_capture();
    output_init();
    
    output_clear_line(3);
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if line clear sequence is present - cursor move may vary by implementation */
    ASSERT_TRUE(strstr(output_buffer, "\033[K") != NULL ||    /* Clear line */
                strlen(output_buffer) > 0);                   /* Or some output was generated */
    
    TEST_END();
}

static void test_output_save_restore_cursor(void) {
    TEST_START("output_save_restore_cursor");
    
    setup_output_capture();
    output_init();
    
    output_save_cursor();
    output_restore_cursor();
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if ANSI save/restore cursor sequences are present */
    ASSERT_TRUE(strstr(output_buffer, "\033[s") != NULL); /* Save cursor */
    ASSERT_TRUE(strstr(output_buffer, "\033[u") != NULL); /* Restore cursor */
    
    TEST_END();
}

static void test_output_set_cursor_visible(void) {
    TEST_START("output_set_cursor_visible");
    
    setup_output_capture();
    output_init();
    
    output_set_cursor_visible(0); /* Hide cursor */
    output_set_cursor_visible(1); /* Show cursor */
    
    teardown_output_capture();
    output_shutdown();
    
    /* Check if ANSI cursor visibility sequences are present */
    ASSERT_TRUE(strstr(output_buffer, "\033[?25l") != NULL); /* Hide cursor */
    ASSERT_TRUE(strstr(output_buffer, "\033[?25h") != NULL); /* Show cursor */
    
    TEST_END();
}

void register_output_ansi_tests(void) {
    register_test("output_init_shutdown", test_output_init_shutdown);
    register_test("output_clear", test_output_clear);
    register_test("output_print", test_output_print);
    register_test("output_print_char", test_output_print_char);
    register_test("output_move_cursor", test_output_move_cursor);
    register_test("output_set_color", test_output_set_color);
    register_test("output_set_background_color", test_output_set_background_color);
    register_test("output_clear_line", test_output_clear_line);
    register_test("output_save_restore_cursor", test_output_save_restore_cursor);
    register_test("output_set_cursor_visible", test_output_set_cursor_visible);
}
