#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/select.h>
#include <signal.h>
#include <errno.h>

/**
 * ANSI Input Driver
 * 
 * Handles input with ANSI terminal features including ^H (backspace) support.
 * Provides line editing capabilities with backspace handling.
 */

static struct termios original_termios;
static int echo_enabled = 1;
static int initialized = 0;
static int raw_mode = 0;
static int timeout_ms = 0;
static int mouse_enabled = 0;
static int signal_handling = 0;
static long chars_read_count = 0;
static long lines_read_count = 0;

/* ========== INPUT MANAGEMENT ========== */

void input_flush(void) {
    tcflush(STDIN_FILENO, TCIFLUSH);
}

void input_get_stats(long *chars_read, long *lines_read) {
    if (chars_read) *chars_read = chars_read_count;
    if (lines_read) *lines_read = lines_read_count;
}

void input_init(void) {
    if (initialized) return;
    
    // Save original terminal settings
    tcgetattr(STDIN_FILENO, &original_termios);
    initialized = 1;
}

int input_key_available(void) {
    if (!initialized) input_init();
    
    // Set non-blocking mode
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
    
    struct termios raw_termios = original_termios;
    raw_termios.c_lflag &= ~(ICANON | ECHO);
    raw_termios.c_cc[VMIN] = 0;
    raw_termios.c_cc[VTIME] = 0;
    
    tcsetattr(STDIN_FILENO, TCSANOW, &raw_termios);
    
    int ch = getchar();
    int available = (ch != EOF);
    
    if (available) {
        ungetc(ch, stdin); // Put the character back
    }
    
    // Restore settings
    tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
    fcntl(STDIN_FILENO, F_SETFL, flags); // Restore blocking mode
    
    return available;
}

void input_set_echo(int echo) {
    echo_enabled = echo;
}

void input_set_raw_mode(int raw) {
    raw_mode = raw;
}

void input_set_signal_handling(int enable) {
    signal_handling = enable;
    // Would set up signal handlers for SIGINT, SIGTERM, etc.
}

void input_set_timeout(int timeout_ms) {
    timeout_ms = timeout_ms;
}

void input_shutdown(void) {
    if (initialized) {
        if (mouse_enabled) {
            printf("\033[?1000l"); // Disable mouse reporting
            fflush(stdout);
        }
        // Restore original terminal settings
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
        initialized = 0;
    }
}

/* ========== KEYBOARD INPUT ========== */

char input_get_key(void) {
    if (!initialized) input_init();
    
    struct termios raw_termios = original_termios;
    raw_termios.c_lflag &= ~(ICANON | ECHO); // Disable canonical mode and echo
    raw_termios.c_cc[VMIN] = 1;  // Minimum characters to read
    raw_termios.c_cc[VTIME] = 0; // No timeout
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_termios);
    
    char ch = getchar();
    
    // Restore original settings
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
    
    return ch;
}

int input_get_key_timeout(int timeout_ms) {
    if (!initialized) input_init();
    
    struct termios raw_termios = original_termios;
    raw_termios.c_lflag &= ~(ICANON | ECHO);
    raw_termios.c_cc[VMIN] = 0;
    raw_termios.c_cc[VTIME] = 0;
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_termios);
    
    fd_set readfds;
    struct timeval timeout;
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    
    timeout.tv_sec = timeout_ms / 1000;
    timeout.tv_usec = (timeout_ms % 1000) * 1000;
    
    int result = select(STDIN_FILENO + 1, &readfds, NULL, NULL, 
                       timeout_ms > 0 ? &timeout : NULL);
    
    int ch = 0;
    if (result > 0) {
        ch = getchar();
        chars_read_count++;
    } else if (result == 0) {
        ch = 0; // Timeout
    } else {
        ch = -1; // Error
    }
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
    return ch;
}

int input_get_line(char *buffer, int size) {
    if (!initialized) input_init();
    if (!buffer || size <= 0) return -1;
    
    struct termios raw_termios = original_termios;
    raw_termios.c_lflag &= ~ICANON; // Disable canonical mode but keep echo if enabled
    if (!echo_enabled) {
        raw_termios.c_lflag &= ~ECHO;
    }
    raw_termios.c_cc[VMIN] = 1;
    raw_termios.c_cc[VTIME] = 0;
    
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_termios);
    
    int pos = 0;
    char ch;
    
    while (pos < size - 1) {
        ch = getchar();
        
        if (ch == '\n' || ch == '\r') {
            // End of line
            if (echo_enabled) {
                printf("\n");
                fflush(stdout);
            }
            break;
        } else if (ch == '\b' || ch == 0x7F || ch == 0x08) {
            // Backspace (^H is 0x08, DEL is 0x7F, \b is backspace)
            if (pos > 0) {
                pos--;
                if (echo_enabled) {
                    printf("\b \b"); // Move back, print space, move back again
                    fflush(stdout);
                }
            }
        } else if (ch >= 32 && ch <= 126) {
            // Printable character
            buffer[pos++] = ch;
            if (echo_enabled) {
                printf("%c", ch);
                fflush(stdout);
            }
        }
        // Ignore other control characters
    }
    
    buffer[pos] = '\0';
    
    // Restore original settings
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_termios);
    
    return pos;
}

int input_get_special_key(int *key) {
    if (!initialized) input_init();
    if (!key) return -1;
    
    char seq[4];
    int ch = input_get_key();
    
    if (ch != 27) { // Not an escape sequence
        *key = ch;
        return KEY_TYPE_NORMAL;
    }
    
    // Read escape sequence
    seq[0] = input_get_key();
    if (seq[0] == '[') {
        seq[1] = input_get_key();
        
        switch (seq[1]) {
            case 'A': *key = KEY_UP; return KEY_TYPE_ARROW;
            case 'B': *key = KEY_DOWN; return KEY_TYPE_ARROW;
            case 'C': *key = KEY_RIGHT; return KEY_TYPE_ARROW;
            case 'D': *key = KEY_LEFT; return KEY_TYPE_ARROW;
            case 'H': *key = KEY_HOME; return KEY_TYPE_SPECIAL;
            case 'F': *key = KEY_END; return KEY_TYPE_SPECIAL;
            case '1':
                seq[2] = input_get_key();
                if (seq[2] == '~') { *key = KEY_HOME; return KEY_TYPE_SPECIAL; }
                break;
            case '2':
                seq[2] = input_get_key();
                if (seq[2] == '~') { *key = KEY_INSERT; return KEY_TYPE_SPECIAL; }
                break;
            case '3':
                seq[2] = input_get_key();
                if (seq[2] == '~') { *key = KEY_DELETE; return KEY_TYPE_SPECIAL; }
                break;
            case '5':
                seq[2] = input_get_key();
                if (seq[2] == '~') { *key = KEY_PAGE_UP; return KEY_TYPE_SPECIAL; }
                break;
            case '6':
                seq[2] = input_get_key();
                if (seq[2] == '~') { *key = KEY_PAGE_DOWN; return KEY_TYPE_SPECIAL; }
                break;
        }
    } else if (seq[0] == 'O') {
        seq[1] = input_get_key();
        switch (seq[1]) {
            case 'P': *key = KEY_F1; return KEY_TYPE_FUNCTION;
            case 'Q': *key = KEY_F2; return KEY_TYPE_FUNCTION;
            case 'R': *key = KEY_F3; return KEY_TYPE_FUNCTION;
            case 'S': *key = KEY_F4; return KEY_TYPE_FUNCTION;
        }
    }
    
    *key = 27; // Return ESC if we can't parse the sequence
    return KEY_TYPE_SPECIAL;
}

/* ========== MOUSE INPUT ========== */

void input_enable_mouse(int enable) {
    mouse_enabled = enable;
    if (enable) {
        printf("\033[?1000h"); // Enable mouse reporting
    } else {
        printf("\033[?1000l"); // Disable mouse reporting
    }
    fflush(stdout);
}

int input_get_mouse_event(int *x, int *y, int *buttons) {
    // Mouse events come as escape sequences: ESC[M<button><x><y>
    // This is a simplified implementation
    if (!mouse_enabled) return 0;
    
    // Would need to parse mouse escape sequences
    // For now, return no event
    if (x) *x = 0;
    if (y) *y = 0;
    if (buttons) *buttons = 0;
    return 0;
}
