#include "ahcon.h"
#include <ncurses.h>

/**
 * NCurses Implementation
 * 
 * Uses the NCurses library for advanced terminal management.
 * Provides robust functionality including window management,
 * input handling, and screen redrawing.
 */

void ahcon_init(void) {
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

void ahcon_clear(void) {
    clear();   // Clear the screen using NCurses
    refresh(); // Refresh the screen to apply changes
}

void ahcon_set_color(int color) {
    if (has_colors()) {
        // NCurses supports 8 basic colors (use 0-7 for colors)
        // Map color to valid range
        int fg_color = color % 8;
        init_pair(1, fg_color, -1); // Use default background
        attron(COLOR_PAIR(1));      // Enable color pair
    }
}

void ahcon_move_cursor(int x, int y) {
    move(y, x);  // Move cursor to (x, y) using NCurses function
}

void ahcon_print(const char *text) {
    printw("%s", text);  // Print text to the screen using NCurses
    refresh();           // Refresh the screen to apply changes
}

char ahcon_get_key(void) {
    int ch = getch();  // Get a single key from the user using NCurses
    return (char)ch;   // Convert to char (handles basic ASCII)
}

void ahcon_get_line(char *buffer, int size) {
    echo();              // Enable echoing for user input
    getnstr(buffer, size - 1); // Get string from user input (size-1 for null terminator)
    noecho();            // Disable echoing after getting the input
}

void ahcon_shutdown(void) {
    endwin();  // End NCurses session and clean up
}
