#include "ahcon.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

/**
 * Memory Direct Access Output Driver
 * 
 * Direct memory buffer manipulation for embedded systems or custom display hardware.
 * Provides buffer access functions for systems without standard terminal I/O.
 */

// Memory buffer where the console content will be rendered
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24
static char screen_buffer[SCREEN_HEIGHT][SCREEN_WIDTH];
static int cursor_x = 0;
static int cursor_y = 0;
static int current_color = 7; // Default white

// Helper function to write to the memory buffer directly
static void write_to_buffer(int x, int y, char ch) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;
    screen_buffer[y][x] = ch;
}

// Helper function to get character from buffer
static char read_from_buffer(int x, int y) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return ' ';
    return screen_buffer[y][x];
}

/* ========== DISPLAY MANAGEMENT ========== */

void output_clear(void) {
    // Clear the screen buffer
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            write_to_buffer(x, y, ' ');
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void output_clear_line(int line) {
    if (line >= 0 && line < SCREEN_HEIGHT) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            write_to_buffer(x, line, ' ');
        }
    }
}

void output_clear_to_eos(void) {
    // Clear from cursor to end of screen
    output_clear_to_eol();
    for (int y = cursor_y + 1; y < SCREEN_HEIGHT; y++) {
        output_clear_line(y);
    }
}

void output_clear_to_eol(void) {
    for (int x = cursor_x; x < SCREEN_WIDTH; x++) {
        write_to_buffer(x, cursor_y, ' ');
    }
}

int output_get_screen_size(int *width, int *height) {
    if (width) *width = SCREEN_WIDTH;
    if (height) *height = SCREEN_HEIGHT;
    return 0;
}

void output_init(void) {
    // Initialize screen buffer (clear it)
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            screen_buffer[y][x] = ' ';
        }
    }
    cursor_x = 0;
    cursor_y = 0;
    current_color = 7;
}

void output_shutdown(void) {
    // No shutdown required for memory buffer-based display
    // In a real embedded system, this might flush the buffer to display hardware
}

/* ========== CURSOR CONTROL ========== */

int output_get_cursor_position(int *x, int *y) {
    if (x) *x = cursor_x;
    if (y) *y = cursor_y;
    return 0;
}

void output_move_cursor(int x, int y) {
    // Update cursor position, clamping to valid range
    if (x >= 0 && x < SCREEN_WIDTH) cursor_x = x;
    if (y >= 0 && y < SCREEN_HEIGHT) cursor_y = y;
}

void output_restore_cursor(void) {
    // Would restore cursor position from saved state
    // Implementation depends on save mechanism
}

void output_save_cursor(void) {
    // Would save cursor position in a static variable
    // Already implemented via cursor_x, cursor_y tracking
}

void output_set_cursor_visible(int visible) {
    // Cursor visibility not applicable in memory mode
    (void)visible;
}

/* ========== TEXT OUTPUT ========== */

void output_print(const char *text) {
    // Print text into the screen buffer starting at cursor position
    int x = cursor_x;
    int y = cursor_y;
    
    while (*text != '\0' && y < SCREEN_HEIGHT) {
        if (*text == '\n') {
            // Handle newline
            x = 0;
            y++;
        } else if (*text == '\r') {
            // Handle carriage return
            x = 0;
        } else {
            // Regular character
            if (x < SCREEN_WIDTH) {
                write_to_buffer(x, y, *text);
                x++;
            }
            
            // Wrap to next line if we reach the end
            if (x >= SCREEN_WIDTH) {
                x = 0;
                y++;
            }
        }
        text++;
    }
    
    // Update cursor position
    cursor_x = x;
    cursor_y = y;
}

void output_print_char(char ch) {
    if (cursor_y >= SCREEN_HEIGHT) return;
    
    if (ch == '\n') {
        // Handle newline
        cursor_x = 0;
        cursor_y++;
    } else if (ch == '\r') {
        // Handle carriage return
        cursor_x = 0;
    } else {
        // Regular character
        if (cursor_x < SCREEN_WIDTH) {
            write_to_buffer(cursor_x, cursor_y, ch);
            cursor_x++;
        }
        
        // Wrap to next line if we reach the end
        if (cursor_x >= SCREEN_WIDTH) {
            cursor_x = 0;
            cursor_y++;
        }
    }
}

void output_printf(const char *format, ...) {
    char buffer[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    output_print(buffer);
}

/* ========== TEXT STYLING ========== */

void output_reset_attributes(void) {
    // No attributes to reset in memory mode
}

void output_set_background_color(int color) {
    // Memory direct access doesn't support background colors inherently
    (void)color;
}

void output_set_attributes(int attributes) {
    // Memory direct access doesn't support attributes inherently
    (void)attributes;
}

void output_set_color(int color) {
    // Store color for potential future use (e.g., with color attributes)
    current_color = color;
    // Memory direct access doesn't support colors inherently
    // This can be customized for specific systems that support color attributes
}

/* ========== SCROLLING ========== */

void output_scroll_down(int lines) {
    // Scroll screen buffer down
    for (int i = 0; i < lines && i < SCREEN_HEIGHT; i++) {
        for (int row = SCREEN_HEIGHT - 1; row > 0; row--) {
            for (int col = 0; col < SCREEN_WIDTH; col++) {
                screen_buffer[row][col] = screen_buffer[row - 1][col];
            }
        }
        // Clear top line
        for (int col = 0; col < SCREEN_WIDTH; col++) {
            screen_buffer[0][col] = ' ';
        }
    }
}

void output_scroll_up(int lines) {
    // Scroll screen buffer up
    for (int i = 0; i < lines && i < SCREEN_HEIGHT; i++) {
        for (int row = 0; row < SCREEN_HEIGHT - 1; row++) {
            for (int col = 0; col < SCREEN_WIDTH; col++) {
                screen_buffer[row][col] = screen_buffer[row + 1][col];
            }
        }
        // Clear bottom line
        for (int col = 0; col < SCREEN_WIDTH; col++) {
            screen_buffer[SCREEN_HEIGHT - 1][col] = ' ';
        }
    }
}

void output_set_scroll_region(int top, int bottom) {
    // Scroll regions not implemented in basic memory mode
    (void)top;
    (void)bottom;
}

/* ========== ADDITIONAL UTILITY FUNCTIONS ========== */

/**
 * Get the current screen buffer contents
 * @param buffer Output buffer to copy screen contents to
 * @param buffer_size Size of the output buffer
 */
void output_get_screen_buffer(char *buffer, int buffer_size) {
    int pos = 0;
    for (int y = 0; y < SCREEN_HEIGHT && pos < buffer_size - 1; y++) {
        for (int x = 0; x < SCREEN_WIDTH && pos < buffer_size - 1; x++) {
            buffer[pos++] = read_from_buffer(x, y);
        }
        if (pos < buffer_size - 1) {
            buffer[pos++] = '\n'; // Add newline at end of each row
        }
    }
    buffer[pos] = '\0'; // Null terminate
}
