#include "ahcon.h"
#include <ncurses.h>
#include <stdarg.h>

/**
 * NCurses Output Driver
 * 
 * Uses the NCurses library for advanced terminal output management.
 * Provides robust functionality including window management and color support.
 */

/* ========== DISPLAY MANAGEMENT ========== */

void output_clear(void) {
    clear();   // Clear the screen using NCurses
    refresh(); // Refresh the screen to apply changes
}

void output_clear_line(int line) {
    int old_y, old_x;
    getyx(stdscr, old_y, old_x);
    move(line, 0);
    clrtoeol();
    move(old_y, old_x);
    refresh();
}

void output_clear_to_eos(void) {
    clrtobot();
    refresh();
}

void output_clear_to_eol(void) {
    clrtoeol();
    refresh();
}

int output_get_screen_size(int *width, int *height) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);
    if (width) *width = max_x;
    if (height) *height = max_y;
    return 0;
}

void output_init(void) {
    initscr();           // Initialize NCurses
    raw();               // Disable line buffering
    keypad(stdscr, TRUE); // Enable keypad for function keys
    noecho();            // Disable automatic echoing of input
    
    // Initialize colors if supported
    if (has_colors()) {
        start_color();
        use_default_colors();
    }
}

void output_shutdown(void) {
    endwin();  // End NCurses session and clean up
}

/* ========== CURSOR CONTROL ========== */

int output_get_cursor_position(int *x, int *y) {
    int cur_y, cur_x;
    getyx(stdscr, cur_y, cur_x); // Get current cursor position
    if (x) *x = cur_x;
    if (y) *y = cur_y;
    return 0;
}

void output_move_cursor(int x, int y) {
    move(y, x);  // Move cursor to (x, y) using NCurses function
}

void output_restore_cursor(void) {
    // NCurses doesn't have built-in save/restore, would need custom implementation
}

void output_save_cursor(void) {
    // NCurses doesn't have built-in save/restore, would need custom implementation
}

void output_set_cursor_visible(int visible) {
    curs_set(visible ? 1 : 0);
}

/* ========== TEXT OUTPUT ========== */

void output_print(const char *text) {
    printw("%s", text);  // Print text to the screen using NCurses
    refresh();           // Refresh the screen to apply changes
}

void output_print_char(char ch) {
    addch(ch);   // Add character to the screen
    refresh();   // Refresh the screen to apply changes
}

void output_printf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vwprintw(stdscr, format, args);
    va_end(args);
    refresh();
}

/* ========== TEXT STYLING ========== */

void output_reset_attributes(void) {
    attrset(A_NORMAL);
}

void output_set_background_color(int color) {
    if (has_colors()) {
        int bg_color = color % 8;
        init_pair(2, -1, bg_color);
        attron(COLOR_PAIR(2));
    }
}

void output_set_attributes(int attributes) {
    attrset(A_NORMAL);
    if (attributes & ATTR_BOLD) attron(A_BOLD);
    if (attributes & ATTR_DIM) attron(A_DIM);
    if (attributes & ATTR_UNDERLINE) attron(A_UNDERLINE);
    if (attributes & ATTR_BLINK) attron(A_BLINK);
    if (attributes & ATTR_REVERSE) attron(A_REVERSE);
}

void output_set_color(int color) {
    if (has_colors()) {
        // NCurses supports 8 basic colors (use 0-7 for colors)
        // Map color to valid range
        int fg_color = color % 8;
        init_pair(1, fg_color, -1); // Use default background
        attron(COLOR_PAIR(1));      // Enable color pair
    }
}

/* ========== SCROLLING ========== */

void output_scroll_down(int lines) {
    for (int i = 0; i < lines; i++) {
        scrl(-1);
    }
    refresh();
}

void output_scroll_up(int lines) {
    for (int i = 0; i < lines; i++) {
        scroll(stdscr);
    }
    refresh();
}

void output_set_scroll_region(int top, int bottom) {
    setscrreg(top, bottom);
}
