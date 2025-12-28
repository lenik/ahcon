#ifndef AHCON_H
#define AHCON_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * ahCon: Portable Console API with Separated Output and Input
 * 
 * A portable console API that separates output (text/graphics) and input (keyboard)
 * functionality, allowing different combinations of drivers for maximum flexibility.
 */

/* ========== CONSTANTS AND ENUMS ========== */

/* Text Attributes */
#define ATTR_NORMAL     0x00
#define ATTR_BOLD       0x01
#define ATTR_DIM        0x02
#define ATTR_UNDERLINE  0x04
#define ATTR_BLINK      0x08
#define ATTR_REVERSE    0x10
#define ATTR_STRIKETHROUGH 0x20

/* Key Types */
#define KEY_TYPE_NORMAL   0
#define KEY_TYPE_FUNCTION 1
#define KEY_TYPE_ARROW    2
#define KEY_TYPE_SPECIAL  3

/* Special Key Codes */
#define KEY_UP          0x100
#define KEY_DOWN        0x101
#define KEY_LEFT        0x102
#define KEY_RIGHT       0x103
#define KEY_HOME        0x104
#define KEY_END         0x105
#define KEY_PAGE_UP     0x106
#define KEY_PAGE_DOWN   0x107
#define KEY_INSERT      0x108
#define KEY_DELETE      0x109
#define KEY_BACKSPACE   0x10A
#define KEY_TAB         0x10B
#define KEY_ENTER       0x10C
#define KEY_ESCAPE      0x10D

/* Function Keys */
#define KEY_F1          0x200
#define KEY_F2          0x201
#define KEY_F3          0x202
#define KEY_F4          0x203
#define KEY_F5          0x204
#define KEY_F6          0x205
#define KEY_F7          0x206
#define KEY_F8          0x207
#define KEY_F9          0x208
#define KEY_F10         0x209
#define KEY_F11         0x20A
#define KEY_F12         0x20B

/* Mouse Event Types */
#define MOUSE_MOVE      0x01
#define MOUSE_PRESS     0x02
#define MOUSE_RELEASE   0x03
#define MOUSE_SCROLL    0x04

/* Mouse Buttons */
#define MOUSE_LEFT      0x01
#define MOUSE_RIGHT     0x02
#define MOUSE_MIDDLE    0x04

/* Colors */
#define COLOR_BLACK     0
#define COLOR_RED       1
#define COLOR_GREEN     2
#define COLOR_YELLOW    3
#define COLOR_BLUE      4
#define COLOR_MAGENTA   5
#define COLOR_CYAN      6
#define COLOR_WHITE     7

/* ========== OUTPUT API - GROUPED BY FEATURES ========== */

/* --- Display Management --- */

/**
 * Clear the screen.
 */
void output_clear(void);

/**
 * Clear a specific line.
 * @param line Line number to clear (0-based)
 */
void output_clear_line(int line);

/**
 * Clear from cursor to end of screen.
 */
void output_clear_to_eos(void);

/**
 * Clear from cursor to end of line.
 */
void output_clear_to_eol(void);

/**
 * Get screen dimensions.
 * @param width Pointer to store screen width (can be NULL)
 * @param height Pointer to store screen height (can be NULL)
 * @return 0 on success, -1 if not supported
 */
int output_get_screen_size(int *width, int *height);

/**
 * Initialize the output driver.
 * Must be called before using any output functions.
 */
void output_init(void);

/**
 * Shutdown the output driver (cleanup).
 */
void output_shutdown(void);

/* --- Cursor Control --- */

/**
 * Get current cursor position (if supported by driver).
 * @param x Pointer to store x coordinate (can be NULL)
 * @param y Pointer to store y coordinate (can be NULL)
 * @return 0 on success, -1 if not supported
 */
int output_get_cursor_position(int *x, int *y);

/**
 * Move the cursor to (x, y) position.
 * @param x Column position (0-based)
 * @param y Row position (0-based)
 */
void output_move_cursor(int x, int y);

/**
 * Restore previously saved cursor position.
 */
void output_restore_cursor(void);

/**
 * Save current cursor position.
 */
void output_save_cursor(void);

/**
 * Show or hide the cursor.
 * @param visible 1 to show cursor, 0 to hide
 */
void output_set_cursor_visible(int visible);

/* --- Text Output --- */

/**
 * Print text at the current cursor position.
 * @param text Null-terminated string to print
 */
void output_print(const char *text);

/**
 * Print a single character at the current cursor position.
 * @param ch Character to print
 */
void output_print_char(char ch);

/**
 * Print formatted text (printf-style).
 * @param format Format string
 * @param ... Variable arguments
 */
void output_printf(const char *format, ...);

/* --- Text Styling --- */

/**
 * Reset all text attributes to default.
 */
void output_reset_attributes(void);

/**
 * Set background color.
 * @param color Background color code
 */
void output_set_background_color(int color);

/**
 * Set text attributes (bold, underline, etc.).
 * @param attributes Bitwise OR of attribute flags
 */
void output_set_attributes(int attributes);

/**
 * Set text color.
 * @param color Color code (0-255 for ANSI, 0-7 for NCurses)
 */
void output_set_color(int color);

/* --- Scrolling --- */

/**
 * Scroll the screen down by specified lines.
 * @param lines Number of lines to scroll
 */
void output_scroll_down(int lines);

/**
 * Scroll the screen up by specified lines.
 * @param lines Number of lines to scroll
 */
void output_scroll_up(int lines);

/**
 * Set a rectangular region for scrolling.
 * @param top Top line of scroll region
 * @param bottom Bottom line of scroll region
 */
void output_set_scroll_region(int top, int bottom);

/* ========== INPUT API - GROUPED BY FEATURES ========== */

/* --- Input Management --- */

/**
 * Flush input buffer.
 */
void input_flush(void);

/**
 * Get input statistics.
 * @param chars_read Pointer to store total characters read
 * @param lines_read Pointer to store total lines read
 */
void input_get_stats(long *chars_read, long *lines_read);

/**
 * Initialize the input driver.
 * Must be called before using any input functions.
 */
void input_init(void);

/**
 * Check if a key is available for reading (non-blocking).
 * @return 1 if key available, 0 if no key available
 */
int input_key_available(void);

/**
 * Set input echo mode.
 * @param echo 1 to enable echo, 0 to disable
 */
void input_set_echo(int echo);

/**
 * Enable or disable raw input mode.
 * @param raw 1 for raw mode, 0 for cooked mode
 */
void input_set_raw_mode(int raw);

/**
 * Set signal handling for input interruption.
 * @param enable 1 to enable signal handling, 0 to disable
 */
void input_set_signal_handling(int enable);

/**
 * Set input timeout for blocking operations.
 * @param timeout_ms Timeout in milliseconds
 */
void input_set_timeout(int timeout_ms);

/**
 * Shutdown the input driver (cleanup).
 */
void input_shutdown(void);

/* --- Keyboard Input --- */

/**
 * Read a single key from input.
 * @return Character read from input, or 0 if no input available
 */
char input_get_key(void);

/**
 * Read a key with timeout.
 * @param timeout_ms Timeout in milliseconds (0 = no timeout)
 * @return Character read, 0 if timeout, -1 on error
 */
int input_get_key_timeout(int timeout_ms);

/**
 * Read a line of input with editing support.
 * @param buffer Buffer to store the input line
 * @param size Maximum size of the buffer
 * @return Number of characters read, or -1 on error
 */
int input_get_line(char *buffer, int size);

/**
 * Read special keys (function keys, arrow keys, etc.).
 * @param key Pointer to store key code
 * @return Key type (normal, function, arrow, etc.)
 */
int input_get_special_key(int *key);

/* --- Mouse Input --- */

/**
 * Enable or disable mouse input.
 * @param enable 1 to enable mouse, 0 to disable
 */
void input_enable_mouse(int enable);

/**
 * Read mouse event.
 * @param x Pointer to store mouse x coordinate
 * @param y Pointer to store mouse y coordinate
 * @param buttons Pointer to store button state
 * @return Mouse event type, 0 if no event
 */
int input_get_mouse_event(int *x, int *y, int *buttons);

/* ========== CONSOLE API - GROUPED BY FEATURES ========== */

/* --- Console Management --- */

/**
 * Make a beep sound.
 */
void ahcon_beep(void);

/**
 * Get console capabilities.
 * @param caps Pointer to store capability flags
 * @return 0 on success, -1 on error
 */
int ahcon_get_capabilities(unsigned int *caps);

/**
 * Get the console window title.
 * @param buffer Buffer to store title
 * @param size Buffer size
 * @return 0 on success, -1 if not supported
 */
int ahcon_get_title(char *buffer, int size);

/**
 * Initialize both output and input drivers.
 * Equivalent to calling output_init() and input_init().
 */
void ahcon_init(void);

/**
 * Enable or disable alternate screen buffer.
 * @param enable 1 to enable, 0 to disable
 * @return 0 on success, -1 if not supported
 */
int ahcon_set_alternate_screen(int enable);

/**
 * Set console icon (if supported).
 * @param icon_path Path to icon file
 * @return 0 on success, -1 if not supported
 */
int ahcon_set_icon(const char *icon_path);

/**
 * Set the console window title.
 * @param title Title string
 */
void ahcon_set_title(const char *title);

/**
 * Shutdown both output and input drivers.
 * Equivalent to calling output_shutdown() and input_shutdown().
 */
void ahcon_shutdown(void);

/* --- State Management --- */

/**
 * Restore console state.
 * @param state State handle from ahcon_save_state()
 * @return 0 on success, -1 on error
 */
int ahcon_restore_state(int state);

/**
 * Save console state.
 * @return State handle, or -1 on error
 */
int ahcon_save_state(void);

/* --- Window Control --- */

/**
 * Maximize the console window.
 * @return 0 on success, -1 if not supported
 */
int ahcon_maximize(void);

/**
 * Minimize the console window.
 * @return 0 on success, -1 if not supported
 */
int ahcon_minimize(void);

/**
 * Restore the console window.
 * @return 0 on success, -1 if not supported
 */
int ahcon_restore(void);

/**
 * Set console window position.
 * @param x X coordinate
 * @param y Y coordinate
 * @return 0 on success, -1 if not supported
 */
int ahcon_set_window_position(int x, int y);

/**
 * Set console window size.
 * @param width Window width
 * @param height Window height
 * @return 0 on success, -1 if not supported
 */
int ahcon_set_window_size(int width, int height);

/* Console Capability Flags */
#define CAP_COLOR           0x0001
#define CAP_MOUSE           0x0002
#define CAP_RESIZE          0x0004
#define CAP_TITLE           0x0008
#define CAP_ICON            0x0010
#define CAP_WINDOW_CONTROL  0x0020
#define CAP_ALTERNATE_SCREEN 0x0040
#define CAP_SCROLLING       0x0080
#define CAP_ATTRIBUTES      0x0100
#define CAP_SPECIAL_KEYS    0x0200

#ifdef __cplusplus
}
#endif

#endif /* AHCON_H */
