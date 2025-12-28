#include "ahcon.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

/**
 * Memory Direct Access Implementation
 * 
 * Designed for embedded systems or environments where the program
 * can directly manipulate memory buffers. Useful for systems without
 * support for ANSI or NCurses.
 */

// Memory buffer where the console content will be rendered
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24
static char screen_buffer[SCREEN_HEIGHT][SCREEN_WIDTH];
static int cursor_x = 0;
static int cursor_y = 0;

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

void ahcon_init(void) {
    // Initialize screen buffer (clear it)
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            screen_buffer[y][x] = ' ';
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void ahcon_clear(void) {
    // Clear the screen buffer
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            write_to_buffer(x, y, ' ');
        }
    }
    cursor_x = 0;
    cursor_y = 0;
}

void ahcon_set_color(int color) {
    // Memory direct access doesn't support colors inherently
    // This can be customized for specific systems that support color attributes
    // For now, this is a no-op
    (void)color; // Suppress unused parameter warning
}

void ahcon_move_cursor(int x, int y) {
    // Update cursor position, clamping to valid range
    if (x >= 0 && x < SCREEN_WIDTH) cursor_x = x;
    if (y >= 0 && y < SCREEN_HEIGHT) cursor_y = y;
}

void ahcon_print(const char *text) {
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

char ahcon_get_key(void) {
    // In memory direct access mode, this would typically need a custom input method
    // For now, fallback to standard input
    return getchar();
}

void ahcon_get_line(char *buffer, int size) {
    // Simple implementation for reading a line
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove trailing newline if present
        int len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

void ahcon_shutdown(void) {
    // No shutdown required for memory buffer-based display
    // In a real embedded system, this might flush the buffer to display hardware
}

// Additional utility functions for memory direct access implementation

/**
 * Get the current screen buffer contents
 * @param buffer Output buffer to copy screen contents to
 * @param buffer_size Size of the output buffer
 */
void ahcon_get_screen_buffer(char *buffer, int buffer_size) {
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

/**
 * Get current cursor position
 * @param x Pointer to store x coordinate
 * @param y Pointer to store y coordinate
 */
void ahcon_get_cursor_position(int *x, int *y) {
    if (x) *x = cursor_x;
    if (y) *y = cursor_y;
}
