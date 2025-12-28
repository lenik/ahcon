#include "test_framework.h"
#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Test memory output driver functionality */

static void test_memory_output_init_shutdown(void) {
    TEST_START("memory_output_init_shutdown");
    
    /* Test basic init/shutdown cycle */
    output_init();
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_clear(void) {
    TEST_START("memory_output_clear");
    
    output_init();
    
    /* Clear should not crash */
    output_clear();
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_print(void) {
    TEST_START("memory_output_print");
    
    output_init();
    
    /* Print operations should not crash */
    output_print("Hello, Memory!");
    output_print("Multiple lines\nof text");
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_print_char(void) {
    TEST_START("memory_output_print_char");
    
    output_init();
    
    /* Character printing should not crash */
    output_print_char('A');
    output_print_char('\n');
    output_print_char('B');
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_move_cursor(void) {
    TEST_START("memory_output_move_cursor");
    
    output_init();
    
    /* Cursor movement should not crash */
    output_move_cursor(0, 0);
    output_move_cursor(10, 5);
    output_move_cursor(79, 23); /* Common terminal bounds */
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_get_cursor_position(void) {
    TEST_START("memory_output_get_cursor_position");
    
    output_init();
    
    int x, y;
    int result = output_get_cursor_position(&x, &y);
    
    /* Should return success or failure, but not crash */
    ASSERT_TRUE(result == 0 || result == -1);
    
    if (result == 0) {
        /* If supported, coordinates should be reasonable */
        ASSERT_TRUE(x >= 0);
        ASSERT_TRUE(y >= 0);
    }
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_get_screen_size(void) {
    TEST_START("memory_output_get_screen_size");
    
    output_init();
    
    int width, height;
    int result = output_get_screen_size(&width, &height);
    
    /* Should return success or failure, but not crash */
    ASSERT_TRUE(result == 0 || result == -1);
    
    if (result == 0) {
        /* If supported, dimensions should be positive */
        ASSERT_TRUE(width > 0);
        ASSERT_TRUE(height > 0);
    }
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_set_color(void) {
    TEST_START("memory_output_set_color");
    
    output_init();
    
    /* Color setting should not crash */
    output_set_color(COLOR_RED);
    output_set_color(COLOR_GREEN);
    output_set_color(COLOR_BLUE);
    output_set_color(255); /* Max color value */
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_set_background_color(void) {
    TEST_START("memory_output_set_background_color");
    
    output_init();
    
    /* Background color setting should not crash */
    output_set_background_color(COLOR_BLACK);
    output_set_background_color(COLOR_WHITE);
    output_set_background_color(COLOR_CYAN);
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_clear_operations(void) {
    TEST_START("memory_output_clear_operations");
    
    output_init();
    
    /* Various clear operations should not crash */
    output_clear_line(0);
    output_clear_line(10);
    output_clear_to_eol();
    output_clear_to_eos();
    
    output_shutdown();
    
    TEST_END();
}

static void test_memory_output_cursor_operations(void) {
    TEST_START("memory_output_cursor_operations");
    
    output_init();
    
    /* Cursor operations should not crash */
    output_save_cursor();
    output_move_cursor(5, 5);
    output_restore_cursor();
    output_set_cursor_visible(0);
    output_set_cursor_visible(1);
    
    output_shutdown();
    
    TEST_END();
}

void register_output_memory_tests(void) {
    register_test("memory_output_init_shutdown", test_memory_output_init_shutdown);
    register_test("memory_output_clear", test_memory_output_clear);
    register_test("memory_output_print", test_memory_output_print);
    register_test("memory_output_print_char", test_memory_output_print_char);
    register_test("memory_output_move_cursor", test_memory_output_move_cursor);
    register_test("memory_output_get_cursor_position", test_memory_output_get_cursor_position);
    register_test("memory_output_get_screen_size", test_memory_output_get_screen_size);
    register_test("memory_output_set_color", test_memory_output_set_color);
    register_test("memory_output_set_background_color", test_memory_output_set_background_color);
    register_test("memory_output_clear_operations", test_memory_output_clear_operations);
    register_test("memory_output_cursor_operations", test_memory_output_cursor_operations);
}
