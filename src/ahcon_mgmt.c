#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/**
 * Console Management Implementation
 * 
 * Provides console window management, capabilities detection,
 * and state management functionality.
 */

static char current_title[256] = "";
static int saved_states[10]; // Simple state storage
static int next_state_id = 0;

/* ========== CONSOLE MANAGEMENT ========== */

void ahcon_beep(void) {
    printf("\007"); // ASCII bell character
    fflush(stdout);
}

int ahcon_get_capabilities(unsigned int *caps) {
    if (!caps) return -1;
    
    // Basic ANSI terminal capabilities
    *caps = CAP_COLOR | CAP_SCROLLING | CAP_ATTRIBUTES | CAP_SPECIAL_KEYS;
    
    // Check if we're in a more advanced terminal
    char *term = getenv("TERM");
    if (term) {
        if (strstr(term, "xterm") || strstr(term, "screen")) {
            *caps |= CAP_TITLE | CAP_RESIZE;
        }
        if (strstr(term, "xterm")) {
            *caps |= CAP_MOUSE | CAP_ALTERNATE_SCREEN;
        }
    }
    
    return 0;
}

int ahcon_get_title(char *buffer, int size) {
    if (!buffer || size <= 0) return -1;
    
    strncpy(buffer, current_title, size - 1);
    buffer[size - 1] = '\0';
    return 0;
}

int ahcon_set_alternate_screen(int enable) {
    if (enable) {
        printf("\033[?1049h"); // Enable alternate screen buffer
    } else {
        printf("\033[?1049l"); // Disable alternate screen buffer
    }
    fflush(stdout);
    return 0;
}

int ahcon_set_icon(const char *icon_path) {
    // Most terminals don't support setting icons via escape sequences
    // This would be platform-specific implementation
    (void)icon_path; // Suppress unused parameter warning
    return -1; // Not supported in basic ANSI implementation
}

void ahcon_set_title(const char *title) {
    if (!title) return;
    
    printf("\033]0;%s\007", title); // ANSI escape sequence to set title
    fflush(stdout);
    
    // Store title for retrieval
    strncpy(current_title, title, sizeof(current_title) - 1);
    current_title[sizeof(current_title) - 1] = '\0';
}

/* ========== STATE MANAGEMENT ========== */

int ahcon_restore_state(int state) {
    if (state < 0 || state >= 10 || !saved_states[state]) return -1;
    
    // Restore cursor position
    printf("\033[u"); // Restore cursor
    fflush(stdout);
    
    saved_states[state] = 0; // Mark as free
    return 0;
}

int ahcon_save_state(void) {
    if (next_state_id >= 10) return -1; // Simple limit
    
    // Save cursor position and attributes
    printf("\033[s"); // Save cursor
    fflush(stdout);
    
    int state_id = next_state_id++;
    saved_states[state_id] = 1; // Mark as used
    return state_id;
}

/* ========== WINDOW CONTROL ========== */

int ahcon_maximize(void) {
    // Terminal window control is not standardized
    return -1; // Not supported in basic implementation
}

int ahcon_minimize(void) {
    // Terminal window control is not standardized
    // Would require platform-specific implementation
    return -1; // Not supported in basic implementation
}

int ahcon_restore(void) {
    // Terminal window control is not standardized
    return -1; // Not supported in basic implementation
}

int ahcon_set_window_position(int x, int y) {
    // Some terminals support this via escape sequences
    printf("\033[3;%d;%dt", x, y);
    fflush(stdout);
    return 0; // Assume success, though not all terminals support this
}

int ahcon_set_window_size(int width, int height) {
    // Some terminals support this via escape sequences
    printf("\033[8;%d;%dt", height, width);
    fflush(stdout);
    return 0; // Assume success, though not all terminals support this
}
