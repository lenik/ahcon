#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * ANSI Terminal Implementation
 * 
 * Uses ANSI escape codes for terminal control.
 * Compatible with most Unix-like systems and Windows 10+.
 */

void ahcon_init(void) {
    // No special initialization needed for ANSI Terminal
    // Enable ANSI processing on Windows if needed
    #ifdef _WIN32
    system(""); // This enables ANSI processing on Windows 10+
    #endif
}

void ahcon_clear(void) {
    printf("\033[H\033[J"); // ANSI escape code to clear screen and move cursor to home
    fflush(stdout);
}

void ahcon_set_color(int color) {
    printf("\033[38;5;%dm", color); // Set text color using ANSI 256 colors
    fflush(stdout);
}

void ahcon_move_cursor(int x, int y) {
    printf("\033[%d;%dH", y + 1, x + 1); // Move cursor to (x, y) - ANSI uses 1-based indexing
    fflush(stdout);
}

void ahcon_print(const char *text) {
    printf("%s", text); // Print text as is
    fflush(stdout);
}

char ahcon_get_key(void) {
    char ch;
    ch = getchar(); // Read a single character from standard input
    return ch;
}

void ahcon_get_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove trailing newline if present
        int len = 0;
        while (buffer[len] != '\0') len++;
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

void ahcon_shutdown(void) {
    // Reset terminal attributes
    printf("\033[0m"); // Reset all attributes
    fflush(stdout);
}
