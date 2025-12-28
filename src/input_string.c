#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * String Buffer Input Driver
 * 
 * Reads input from a pre-configured string buffer.
 * Useful for automated testing, scripted input, or embedded systems
 * where input comes from memory rather than interactive devices.
 */

static char *input_buffer = NULL;
static int buffer_size = 0;
static int buffer_pos = 0;
static int echo_enabled = 1;
static int initialized = 0;

/* ========== INPUT MANAGEMENT ========== */

void input_flush(void) {
    // Reset buffer position to flush remaining input
    buffer_pos = buffer_size - 1;
}

void input_get_stats(long *chars_read, long *lines_read) {
    if (chars_read) *chars_read = buffer_pos;
    if (lines_read) *lines_read = 0; // Would need to count newlines
}

void input_init(void) {
    if (initialized) return;
    
    // Initialize with empty buffer if none set
    if (input_buffer == NULL) {
        input_buffer = malloc(1);
        if (input_buffer) {
            input_buffer[0] = '\0';
            buffer_size = 1;
        }
    }
    buffer_pos = 0;
    initialized = 1;
}

int input_key_available(void) {
    if (!initialized) input_init();
    if (!input_buffer || buffer_pos >= buffer_size - 1) return 0;
    
    return (input_buffer[buffer_pos] != '\0');
}

void input_set_echo(int echo) {
    echo_enabled = echo;
}

void input_set_raw_mode(int raw) {
    (void)raw; // Not applicable for string buffer
}

void input_set_signal_handling(int enable) {
    (void)enable; // Not applicable for string buffer
}

void input_set_timeout(int timeout_ms) {
    (void)timeout_ms; // Not applicable for string buffer
}

void input_shutdown(void) {
    if (initialized && input_buffer) {
        free(input_buffer);
        input_buffer = NULL;
        buffer_size = 0;
        buffer_pos = 0;
    }
    initialized = 0;
}

/* ========== KEYBOARD INPUT ========== */

char input_get_key(void) {
    if (!initialized) input_init();
    if (!input_buffer || buffer_pos >= buffer_size - 1) return 0;
    
    char ch = input_buffer[buffer_pos];
    if (ch != '\0') {
        buffer_pos++;
        return ch;
    }
    return 0; // End of buffer
}

int input_get_key_timeout(int timeout_ms) {
    (void)timeout_ms; // String buffer doesn't support timeouts
    return input_get_key();
}

int input_get_line(char *buffer, int size) {
    if (!initialized) input_init();
    if (!buffer || size <= 0 || !input_buffer) return -1;
    
    int pos = 0;
    char ch;
    
    while (pos < size - 1 && buffer_pos < buffer_size - 1) {
        ch = input_buffer[buffer_pos];
        
        if (ch == '\0') {
            // End of input buffer
            break;
        }
        
        buffer_pos++;
        
        if (ch == '\n' || ch == '\r') {
            // End of line
            break;
        } else {
            buffer[pos++] = ch;
        }
    }
    
    buffer[pos] = '\0';
    return pos;
}

int input_get_special_key(int *key) {
    if (!key) return -1;
    char ch = input_get_key();
    *key = ch;
    return KEY_TYPE_NORMAL; // String buffer only provides normal characters
}

/* ========== MOUSE INPUT ========== */

void input_enable_mouse(int enable) {
    (void)enable; // Not applicable for string buffer
}

int input_get_mouse_event(int *x, int *y, int *buttons) {
    if (x) *x = 0;
    if (y) *y = 0;
    if (buttons) *buttons = 0;
    return 0; // No mouse events in string buffer
}

/* ========== STRING BUFFER SPECIFIC FUNCTIONS ========== */

/**
 * Set the input buffer content
 * @param content String content to use as input source
 * @return 0 on success, -1 on error
 */
int input_set_buffer(const char *content) {
    if (!content) return -1;
    
    int new_size = strlen(content) + 1;
    char *new_buffer = realloc(input_buffer, new_size);
    
    if (!new_buffer) return -1;
    
    input_buffer = new_buffer;
    buffer_size = new_size;
    strcpy(input_buffer, content);
    buffer_pos = 0;
    
    return 0;
}

/**
 * Append content to the input buffer
 * @param content String content to append
 * @return 0 on success, -1 on error
 */
int input_append_buffer(const char *content) {
    if (!content) return -1;
    
    int content_len = strlen(content);
    int current_len = input_buffer ? strlen(input_buffer) : 0;
    int new_size = current_len + content_len + 1;
    
    char *new_buffer = realloc(input_buffer, new_size);
    if (!new_buffer) return -1;
    
    input_buffer = new_buffer;
    buffer_size = new_size;
    
    if (current_len == 0) {
        strcpy(input_buffer, content);
    } else {
        strcat(input_buffer, content);
    }
    
    return 0;
}

/**
 * Reset the buffer position to the beginning
 */
void input_reset_position(void) {
    buffer_pos = 0;
}

/**
 * Get current buffer position
 * @return Current position in buffer
 */
int input_get_position(void) {
    return buffer_pos;
}

/**
 * Get remaining characters in buffer
 * @return Number of characters remaining
 */
int input_get_remaining(void) {
    if (!input_buffer) return 0;
    int remaining = strlen(input_buffer + buffer_pos);
    return remaining;
}

/**
 * Load input from file
 * @param filename Path to file containing input data
 * @return 0 on success, -1 on error
 */
int input_load_from_file(const char *filename) {
    if (!filename) return -1;
    
    FILE *file = fopen(filename, "r");
    if (!file) return -1;
    
    // Get file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    if (file_size <= 0) {
        fclose(file);
        return -1;
    }
    
    // Allocate buffer
    char *new_buffer = realloc(input_buffer, file_size + 1);
    if (!new_buffer) {
        fclose(file);
        return -1;
    }
    
    // Read file content
    size_t bytes_read = fread(new_buffer, 1, file_size, file);
    fclose(file);
    
    if (bytes_read != (size_t)file_size) {
        return -1;
    }
    
    new_buffer[file_size] = '\0';
    input_buffer = new_buffer;
    buffer_size = file_size + 1;
    buffer_pos = 0;
    
    return 0;
}
