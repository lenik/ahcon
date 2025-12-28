#define _DEFAULT_SOURCE
#include "ahcon.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/**
 * ahCon Example Program - Separated Output/Input API
 * 
 * Demonstrates the usage of ahCon's separated output and input APIs.
 * This program works with any combination of output and input drivers.
 */

void demo_basic_output(void) {
    output_print("=== ahCon Demo - Separated API ===\n");
    output_print("Testing basic text output...\n\n");
    
    output_print("This is a simple text line.\n");
    output_print("Multiple lines of text\n");
    output_print("can be printed easily.\n\n");
}

void demo_cursor_movement(void) {
    output_print("=== Cursor Movement Demo ===\n");
    
    // Move cursor and print at different positions
    output_move_cursor(10, 5);
    output_print("Text at (10, 5)");
    
    output_move_cursor(20, 7);
    output_print("Text at (20, 7)");
    
    output_move_cursor(5, 9);
    output_print("Text at (5, 9)");
    
    output_move_cursor(0, 11);
    output_print("Back to column 0\n\n");
}

void demo_colors(void) {
    output_print("=== Color Demo ===\n");
    
    // Test different colors (0-7 work well with most terminals)
    for (int color = 0; color < 8; color++) {
        output_set_color(color);
        output_print("Color ");
        char color_str[16];
        snprintf(color_str, sizeof(color_str), "%d", color);
        output_print(color_str);
        output_print(" ");
    }
    
    // Reset to default color
    output_set_color(7); // White/default
    output_print("\n\n");
}

void demo_user_input(void) {
    output_print("=== User Input Demo ===\n");
    
    output_print("Press any key to continue...");
    char key = input_get_key();
    output_print("\nYou pressed: ");
    output_print_char(key);
    output_print("\n");
    
    output_print("Enter your name: ");
    char name[100];
    int len = input_get_line(name, sizeof(name));
    
    if (len >= 0) {
        output_print("Hello, ");
        output_print(name);
        output_print("!\n\n");
    } else {
        output_print("Error reading input.\n\n");
    }
}

void demo_screen_clear(void) {
    output_print("=== Screen Clear Demo ===\n");
    output_print("The screen will be cleared in 3 seconds...\n");
    
    for (int i = 3; i > 0; i--) {
        char countdown[16];
        snprintf(countdown, sizeof(countdown), "%d...\n", i);
        output_print(countdown);
        sleep(1);
    }
    
    output_clear();
    output_print("Screen cleared!\n\n");
}

void demo_echo_control(void) {
    output_print("=== Echo Control Demo ===\n");
    
    output_print("Enter password (no echo): ");
    input_set_echo(0); // Disable echo
    char password[100];
    int len = input_get_line(password, sizeof(password));
    input_set_echo(1); // Re-enable echo
    
    if (len >= 0) {
        output_print("\nPassword entered (length: ");
        char len_str[16];
        snprintf(len_str, sizeof(len_str), "%d", len);
        output_print(len_str);
        output_print(")\n\n");
    } else {
        output_print("\nError reading password.\n\n");
    }
}

void demo_key_availability(void) {
    output_print("=== Key Availability Demo ===\n");
    output_print("Press keys (or wait 5 seconds for timeout)...\n");
    
    int timeout = 50; // 5 seconds in 100ms intervals
    while (timeout > 0) {
        if (input_key_available()) {
            char key = input_get_key();
            output_print("Key pressed: ");
            output_print_char(key);
            output_print("\n");
            if (key == 'q' || key == 'Q') break;
        }
        usleep(100000); // 100ms
        timeout--;
    }
    
    if (timeout == 0) {
        output_print("Timeout reached.\n");
    }
    output_print("\n");
}

void demo_attributes(void) {
    output_print("=== Text Attributes Demo ===\n");
    
    output_set_attributes(ATTR_BOLD);
    output_print("Bold text\n");
    
    output_set_attributes(ATTR_UNDERLINE);
    output_print("Underlined text\n");
    
    output_set_attributes(ATTR_REVERSE);
    output_print("Reversed text\n");
    
    output_set_attributes(ATTR_BOLD | ATTR_UNDERLINE);
    output_print("Bold and underlined text\n");
    
    output_reset_attributes();
    output_print("Normal text\n\n");
}

void demo_special_keys(void) {
    output_print("=== Special Keys Demo ===\n");
    output_print("Press special keys (ESC to exit):\n");
    
    int key;
    int key_type;
    
    while (1) {
        key_type = input_get_special_key(&key);
        
        if (key == KEY_ESCAPE || key == 27) {
            break;
        }
        
        output_print("Key: ");
        switch (key_type) {
            case KEY_TYPE_NORMAL:
                output_printf("Normal '%c' (0x%02X)\n", key, key);
                break;
            case KEY_TYPE_ARROW:
                output_print("Arrow - ");
                switch (key) {
                    case KEY_UP: output_print("UP"); break;
                    case KEY_DOWN: output_print("DOWN"); break;
                    case KEY_LEFT: output_print("LEFT"); break;
                    case KEY_RIGHT: output_print("RIGHT"); break;
                }
                output_print("\n");
                break;
            case KEY_TYPE_FUNCTION:
                output_printf("Function F%d\n", key - KEY_F1 + 1);
                break;
            case KEY_TYPE_SPECIAL:
                output_print("Special - ");
                switch (key) {
                    case KEY_HOME: output_print("HOME"); break;
                    case KEY_END: output_print("END"); break;
                    case KEY_PAGE_UP: output_print("PAGE_UP"); break;
                    case KEY_PAGE_DOWN: output_print("PAGE_DOWN"); break;
                    case KEY_INSERT: output_print("INSERT"); break;
                    case KEY_DELETE: output_print("DELETE"); break;
                    default: output_printf("Unknown (0x%02X)", key); break;
                }
                output_print("\n");
                break;
        }
    }
    output_print("\n");
}

void demo_screen_info(void) {
    output_print("=== Screen Information Demo ===\n");
    
    int width, height;
    if (output_get_screen_size(&width, &height) == 0) {
        output_printf("Screen size: %d x %d\n", width, height);
    } else {
        output_print("Screen size: Not available\n");
    }
    
    int x, y;
    if (output_get_cursor_position(&x, &y) == 0) {
        output_printf("Cursor position: (%d, %d)\n", x, y);
    } else {
        output_print("Cursor position: Not available\n");
    }
    
    unsigned int caps;
    if (ahcon_get_capabilities(&caps) == 0) {
        output_print("Console capabilities:\n");
        if (caps & CAP_COLOR) output_print("  - Color support\n");
        if (caps & CAP_MOUSE) output_print("  - Mouse support\n");
        if (caps & CAP_RESIZE) output_print("  - Window resize\n");
        if (caps & CAP_TITLE) output_print("  - Title setting\n");
        if (caps & CAP_SCROLLING) output_print("  - Scrolling\n");
        if (caps & CAP_ATTRIBUTES) output_print("  - Text attributes\n");
        if (caps & CAP_SPECIAL_KEYS) output_print("  - Special keys\n");
    }
    output_print("\n");
}

void demo_ahcon_management(void) {
    output_print("=== Console Management Demo ===\n");
    
    // Set title
    ahcon_set_title("ahCon Demo - Console Management");
    output_print("Window title set to 'ahCon Demo - Console Management'\n");
    
    // Beep
    output_print("Making a beep sound...\n");
    ahcon_beep();
    
    // Save and restore cursor
    output_print("Saving cursor position...\n");
    output_save_cursor();
    
    output_move_cursor(20, 10);
    output_print("Moved to (20, 10)");
    
    usleep(1000000); // 1 second
    
    output_print("\nRestoring cursor position...\n");
    output_restore_cursor();
    output_print("Back at saved position\n\n");
}

void show_menu(void) {
    output_print("\n=== ahCon Comprehensive Test Menu ===\n");
    output_print("1. Basic Output Test\n");
    output_print("2. Cursor Movement Test\n");
    output_print("3. Color Test\n");
    output_print("4. User Input Test\n");
    output_print("5. Screen Clear Test\n");
    output_print("6. Echo Control Test\n");
    output_print("7. Key Availability Test\n");
    output_print("8. Text Attributes Test\n");
    output_print("9. Special Keys Test\n");
    output_print("10. Screen Information Test\n");
    output_print("11. Console Management Test\n");
    output_print("12. Run All Tests\n");
    output_print("13. Exit\n");
    output_print("Choose an option (1-13): ");
}

int main(void) {
    // Initialize the console (both output and input)
    ahcon_init();
    
    output_print("ahCon Example Program - Separated API\n");
    output_print("==========================================\n\n");
    
    char choice[10];
    int running = 1;
    
    while (running) {
        show_menu();
        int len = input_get_line(choice, sizeof(choice));
        
        if (len < 0) {
            output_print("Error reading input. Exiting.\n");
            break;
        }
        
        output_print("\n");
        
        switch (choice[0]) {
            case '1':
                demo_basic_output();
                break;
                
            case '2':
                demo_cursor_movement();
                break;
                
            case '3':
                demo_colors();
                break;
                
            case '4':
                demo_user_input();
                break;
                
            case '5':
                demo_screen_clear();
                break;
                
            case '6':
                demo_echo_control();
                break;
                
            case '7':
                demo_key_availability();
                break;
                
            case '8':
                demo_attributes();
                break;
                
            case '9':
                demo_special_keys();
                break;
                
            default:
                // Handle two-digit options
                if (choice[0] == '1' && choice[1] == '0') {
                    demo_screen_info();
                } else if (choice[0] == '1' && choice[1] == '1') {
                    demo_ahcon_management();
                } else if (choice[0] == '1' && choice[1] == '2') {
                    // Run all tests
                    demo_basic_output();
                    demo_cursor_movement();
                    demo_colors();
                    demo_user_input();
                    demo_screen_clear();
                    demo_echo_control();
                    demo_key_availability();
                    demo_attributes();
                    demo_special_keys();
                    demo_screen_info();
                    demo_ahcon_management();
                } else if (choice[0] == '1' && choice[1] == '3') {
                    output_print("Goodbye!\n");
                    running = 0;
                } else {
                    output_print("Invalid choice. Please try again.\n\n");
                }
                break;
        }
        
        if (running && choice[0] != '5') { // Don't pause after screen clear
            output_print("Press Enter to continue...");
            input_get_line(choice, sizeof(choice));
        }
    }
    
    // Shutdown the console
    ahcon_shutdown();
    
    return 0;
}
