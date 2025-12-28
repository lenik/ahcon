#include "test_framework.h"
#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Test console API functions */

static void test_ahcon_init_shutdown(void) {
    TEST_START("ahcon_init_shutdown");
    
    /* Test basic init/shutdown cycle */
    ahcon_init();
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_beep(void) {
    TEST_START("ahcon_beep");
    
    ahcon_init();
    
    /* Beep should not crash */
    ahcon_beep();
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_set_title(void) {
    TEST_START("ahcon_set_title");
    
    ahcon_init();
    
    /* Title setting should not crash */
    ahcon_set_title("Test Title");
    ahcon_set_title("Another Title");
    ahcon_set_title("");
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_get_title(void) {
    TEST_START("ahcon_get_title");
    
    ahcon_init();
    
    char buffer[256];
    int result = ahcon_get_title(buffer, sizeof(buffer));
    
    /* Should return success or failure, but not crash */
    ASSERT_TRUE(result == 0 || result == -1);
    
    if (result == 0) {
        /* If supported, buffer should be null-terminated */
        ASSERT_TRUE(strlen(buffer) < sizeof(buffer));
    }
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_get_capabilities(void) {
    TEST_START("ahcon_get_capabilities");
    
    ahcon_init();
    
    unsigned int caps;
    int result = ahcon_get_capabilities(&caps);
    
    /* Should return success or failure, but not crash */
    ASSERT_TRUE(result == 0 || result == -1);
    
    if (result == 0) {
        /* Capabilities should be a valid bitmask */
        ASSERT_TRUE((caps & ~(CAP_COLOR | CAP_MOUSE | CAP_RESIZE | CAP_TITLE | 
                              CAP_ICON | CAP_WINDOW_CONTROL | CAP_ALTERNATE_SCREEN | 
                              CAP_SCROLLING | CAP_ATTRIBUTES | CAP_SPECIAL_KEYS)) == 0);
    }
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_set_alternate_screen(void) {
    TEST_START("ahcon_set_alternate_screen");
    
    ahcon_init();
    
    /* Alternate screen operations should not crash */
    int result1 = ahcon_set_alternate_screen(1);
    int result2 = ahcon_set_alternate_screen(0);
    
    ASSERT_TRUE(result1 == 0 || result1 == -1);
    ASSERT_TRUE(result2 == 0 || result2 == -1);
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_window_operations(void) {
    TEST_START("ahcon_window_operations");
    
    ahcon_init();
    
    /* Window operations should not crash */
    int result1 = ahcon_maximize();
    int result2 = ahcon_minimize();
    int result3 = ahcon_restore();
    int result4 = ahcon_set_window_size(80, 24);
    int result5 = ahcon_set_window_position(100, 100);
    
    /* All should return success or failure */
    ASSERT_TRUE(result1 == 0 || result1 == -1);
    ASSERT_TRUE(result2 == 0 || result2 == -1);
    ASSERT_TRUE(result3 == 0 || result3 == -1);
    ASSERT_TRUE(result4 == 0 || result4 == -1);
    ASSERT_TRUE(result5 == 0 || result5 == -1);
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_state_management(void) {
    TEST_START("ahcon_state_management");
    
    ahcon_init();
    
    /* State management should not crash */
    int state = ahcon_save_state();
    ASSERT_TRUE(state >= -1); /* Should return valid handle or -1 */
    
    if (state >= 0) {
        int result = ahcon_restore_state(state);
        ASSERT_TRUE(result == 0 || result == -1);
    }
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_set_icon(void) {
    TEST_START("ahcon_set_icon");
    
    ahcon_init();
    
    /* Icon setting should not crash */
    int result1 = ahcon_set_icon("/path/to/icon.png");
    int result2 = ahcon_set_icon("");
    int result3 = ahcon_set_icon(NULL);
    
    ASSERT_TRUE(result1 == 0 || result1 == -1);
    ASSERT_TRUE(result2 == 0 || result2 == -1);
    ASSERT_TRUE(result3 == 0 || result3 == -1);
    
    ahcon_shutdown();
    
    TEST_END();
}

static void test_ahcon_multiple_init_shutdown(void) {
    TEST_START("ahcon_multiple_init_shutdown");
    
    /* Test multiple init/shutdown cycles */
    for (int i = 0; i < 3; i++) {
        ahcon_init();
        ahcon_shutdown();
    }
    
    /* Test nested init calls */
    ahcon_init();
    ahcon_init(); /* Should handle gracefully */
    ahcon_shutdown();
    ahcon_shutdown(); /* Should handle gracefully */
    
    TEST_END();
}

void register_console_api_tests(void) {
    register_test("ahcon_init_shutdown", test_ahcon_init_shutdown);
    register_test("ahcon_beep", test_ahcon_beep);
    register_test("ahcon_set_title", test_ahcon_set_title);
    register_test("ahcon_get_title", test_ahcon_get_title);
    register_test("ahcon_get_capabilities", test_ahcon_get_capabilities);
    register_test("ahcon_set_alternate_screen", test_ahcon_set_alternate_screen);
    register_test("ahcon_window_operations", test_ahcon_window_operations);
    register_test("ahcon_state_management", test_ahcon_state_management);
    register_test("ahcon_set_icon", test_ahcon_set_icon);
    register_test("ahcon_multiple_init_shutdown", test_ahcon_multiple_init_shutdown);
}
