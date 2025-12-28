#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <sys/ioctl.h>
#include <unistd.h>

/**
 * ANSI Output Driver
 * 
 * Uses ANSI escape codes for terminal output control.
 * Compatible with most Unix-like systems and Windows 10+.
 */

static int cursor_x = 0;
static int cursor_y = 0;
static int saved_cursor_x = 0;
static int saved_cursor_y = 0;
static int current_attributes = 0;

/* ========== DISPLAY MANAGEMENT ========== */

void output_clear(void) {
    printf("\033[H\033[J"); // ANSI escape code to clear screen and move cursor to home
    fflush(stdout);
    cursor_x = 0;
    cursor_y = 0;
}

void output_clear_line(int line) {
    int old_x = cursor_x, old_y = cursor_y;
    output_move_cursor(0, line);
    printf("\033[2K"); // Clear entire line
    output_move_cursor(old_x, old_y);
    fflush(stdout);
}

void output_clear_to_eos(void) {
    printf("\033[J"); // Clear from cursor to end of screen
    fflush(stdout);
}

void output_clear_to_eol(void) {
    printf("\033[K"); // Clear from cursor to end of line
    fflush(stdout);
}

int output_get_screen_size(int *width, int *height) {
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        if (width) *width = ws.ws_col;
        if (height) *height = ws.ws_row;
        return 0;
    }
    return -1;
}

void output_init(void) {
    // Enable ANSI processing on Windows if needed
    #ifdef _WIN32
    system(""); // This enables ANSI processing on Windows 10+
    #endif
    cursor_x = 0;
    cursor_y = 0;
}

void output_shutdown(void) {
    // Reset terminal attributes
    printf("\033[0m"); // Reset all attributes
    printf("\033[?25h"); // Show cursor
    fflush(stdout);
}

/* ========== CURSOR CONTROL ========== */

int output_get_cursor_position(int *x, int *y) {
    // Return tracked position (ANSI doesn't easily support querying cursor position)
    if (x) *x = cursor_x;
    if (y) *y = cursor_y;
    return 0;
}

void output_move_cursor(int x, int y) {
    printf("\033[%d;%dH", y + 1, x + 1); // Move cursor to (x, y) - ANSI uses 1-based indexing
    fflush(stdout);
    cursor_x = x;
    cursor_y = y;
}

void output_restore_cursor(void) {
    printf("\033[u"); // Restore cursor position
    cursor_x = saved_cursor_x;
    cursor_y = saved_cursor_y;
    fflush(stdout);
}

void output_save_cursor(void) {
    saved_cursor_x = cursor_x;
    saved_cursor_y = cursor_y;
    printf("\033[s"); // Save cursor position
    fflush(stdout);
}

void output_set_cursor_visible(int visible) {
    if (visible) {
        printf("\033[?25h"); // Show cursor
    } else {
        printf("\033[?25l"); // Hide cursor
    }
    fflush(stdout);
}

/* ========== TEXT OUTPUT ========== */

void output_print(const char *text) {
    printf("%s", text);
    fflush(stdout);
    
    // Update cursor position tracking (simple approximation)
    while (*text) {
        if (*text == '\n') {
            cursor_y++;
            cursor_x = 0;
        } else if (*text == '\r') {
            cursor_x = 0;
        } else {
            cursor_x++;
        }
        text++;
    }
}

void output_print_char(char ch) {
    printf("%c", ch);
    fflush(stdout);
    
    // Update cursor position
    if (ch == '\n') {
        cursor_y++;
        cursor_x = 0;
    } else if (ch == '\r') {
        cursor_x = 0;
    } else {
        cursor_x++;
    }
}

void output_printf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    fflush(stdout);
    
    // Update cursor position tracking (simplified)
    // In a real implementation, you'd parse the format string
    // For now, just assume we might have moved
}

/* ========== TEXT STYLING ========== */

void output_reset_attributes(void) {
    printf("\033[0m"); // Reset all attributes
    current_attributes = 0;
    fflush(stdout);
}

void output_set_background_color(int color) {
    printf("\033[48;5;%dm", color); // Set background color using ANSI 256 colors
    fflush(stdout);
}

void output_set_attributes(int attributes) {
    current_attributes = attributes;
    
    // Reset first, then apply attributes
    printf("\033[0m");
    
    if (attributes & ATTR_BOLD) printf("\033[1m");
    if (attributes & ATTR_DIM) printf("\033[2m");
    if (attributes & ATTR_UNDERLINE) printf("\033[4m");
    if (attributes & ATTR_BLINK) printf("\033[5m");
    if (attributes & ATTR_REVERSE) printf("\033[7m");
    if (attributes & ATTR_STRIKETHROUGH) printf("\033[9m");
    
    fflush(stdout);
}

void output_set_color(int color) {
    printf("\033[38;5;%dm", color); // Set text color using ANSI 256 colors
    fflush(stdout);
}

/* ========== SCROLLING ========== */

void output_scroll_down(int lines) {
    for (int i = 0; i < lines; i++) {
        printf("\033[T"); // Scroll down one line
    }
    fflush(stdout);
}

void output_scroll_up(int lines) {
    for (int i = 0; i < lines; i++) {
        printf("\033[S"); // Scroll up one line
    }
    fflush(stdout);
}

void output_set_scroll_region(int top, int bottom) {
    printf("\033[%d;%dr", top + 1, bottom + 1); // Set scroll region (1-based)
    fflush(stdout);
}
