#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>
#include <readline/history.h>
#include <termios.h>
#include <unistd.h>

/**
 * Readline Input Driver
 * 
 * Uses the GNU Readline library for advanced line editing capabilities.
 * Provides history, tab completion, and sophisticated editing features.
 */

static int initialized = 0;
static int echo_enabled = 1;

void input_init(void) {
    if (initialized) return;
    
    // Initialize readline
    rl_initialize();
    
    // Set up basic configuration
    rl_bind_key('\t', rl_complete); // Enable tab completion
    
    initialized = 1;
}

char input_get_key(void) {
    if (!initialized) input_init();
    
    // For single key input, we need to bypass readline and use raw terminal input
    struct termios old_termios, new_termios;
    tcgetattr(STDIN_FILENO, &old_termios);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    new_termios.c_cc[VMIN] = 1;
    new_termios.c_cc[VTIME] = 0;
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios);
    
    char ch = getchar();
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios);
    
    return ch;
}

int input_key_available(void) {
    if (!initialized) input_init();
    
    // Check if input is available using select or similar mechanism
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    
    return select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout) > 0;
}

int input_get_line(char *buffer, int size) {
    if (!initialized) input_init();
    if (!buffer || size <= 0) return -1;
    
    char *line = NULL;
    
    if (echo_enabled) {
        // Use readline for full featured input
        line = readline("");
    } else {
        // For no-echo mode, we need to handle this differently
        // Readline doesn't directly support no-echo, so we fall back to basic input
        struct termios old_termios, new_termios;
        tcgetattr(STDIN_FILENO, &old_termios);
        new_termios = old_termios;
        new_termios.c_lflag &= ~ECHO; // Disable echo
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &new_termios);
        
        line = readline("");
        
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &old_termios);
        printf("\n"); // Add newline since echo was disabled
    }
    
    if (line == NULL) {
        return -1; // EOF or error
    }
    
    // Copy to buffer, ensuring null termination
    int len = strlen(line);
    if (len >= size) {
        len = size - 1;
    }
    strncpy(buffer, line, len);
    buffer[len] = '\0';
    
    // Add to history if non-empty
    if (len > 0 && line[0] != '\0') {
        add_history(line);
    }
    
    free(line);
    return len;
}

void input_set_echo(int echo) {
    echo_enabled = echo;
}

void input_shutdown(void) {
    if (initialized) {
        // Clear history if desired
        // clear_history();
        initialized = 0;
    }
}

/* ========== ADDITIONAL READLINE FEATURES ========== */

/**
 * Set a custom prompt for readline
 * @param prompt The prompt string to display
 */
void input_set_prompt(const char *prompt) {
    if (!initialized) input_init();
    // This would be used in a modified version of input_get_line
    // For now, it's a placeholder for future enhancement
}

/**
 * Load command history from file
 * @param filename Path to history file
 * @return 0 on success, -1 on error
 */
int input_load_history(const char *filename) {
    if (!initialized) input_init();
    return read_history(filename);
}

/**
 * Save command history to file
 * @param filename Path to history file
 * @return 0 on success, -1 on error
 */
int input_save_history(const char *filename) {
    if (!initialized) input_init();
    return write_history(filename);
}
