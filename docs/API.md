# ahCon API Documentation

## Table of Contents
- [Overview](#overview)
- [Core Concepts](#core-concepts)
- [Initialization and Cleanup](#initialization-and-cleanup)
- [Output API](#output-api)
- [Input API](#input-api)
- [Console Management API](#console-management-api)
- [Constants and Enums](#constants-and-enums)
- [Error Handling](#error-handling)
- [Driver-Specific Behavior](#driver-specific-behavior)
- [Code Examples](#code-examples)

## Overview

The ahCon API provides a portable console interface with separated output and input drivers. This allows applications to use different combinations of drivers based on platform requirements and capabilities.

### Header File
```c
#include "ahcon.h"
```

### Linking
```bash
gcc -o myapp myapp.c -lahcon
```

## Core Concepts

### Separated Architecture
ahCon separates console functionality into two independent components:
- **Output Drivers**: Handle text display, cursor movement, colors, and screen management
- **Input Drivers**: Handle keyboard input, line editing, and input buffering

### Driver Combinations
You can mix and match drivers at compile time:
```bash
make OUTPUT_DRIVER=ncurses INPUT_DRIVER=readline  # Full-featured
make OUTPUT_DRIVER=memory INPUT_DRIVER=string     # Embedded systems
make OUTPUT_DRIVER=ansi INPUT_DRIVER=ansi         # Default portable
```

## Initialization and Cleanup

### Combined Initialization
```c
void ahcon_init(void);
void ahcon_shutdown(void);
```

**Description**: Initialize or shutdown both output and input drivers together.

**Usage**:
```c
#include "ahcon.h"

int main() {
    ahcon_init();
    
    // Use ahCon functions here
    
    ahcon_shutdown();
    return 0;
}
```

### Separate Initialization
```c
void output_init(void);
void output_shutdown(void);
void input_init(void);
void input_shutdown(void);
```

**Description**: Initialize output and input drivers independently.

**Usage**:
```c
// Initialize only what you need
output_init();
output_print("Hello, World!\n");
output_shutdown();
```

## Output API

### Display Management

#### `void output_clear(void)`
Clear the entire screen and move cursor to top-left.

#### `void output_clear_line(int line)`
Clear a specific line (0-based indexing).

**Parameters**:
- `line`: Line number to clear (0 = first line)

#### `void output_clear_to_eos(void)`
Clear from cursor position to end of screen.

#### `void output_clear_to_eol(void)`
Clear from cursor position to end of current line.

#### `int output_get_screen_size(int *width, int *height)`
Get the current screen dimensions.

**Parameters**:
- `width`: Pointer to store screen width (can be NULL)
- `height`: Pointer to store screen height (can be NULL)

**Returns**: 0 on success, -1 if not supported by driver

### Cursor Control

#### `void output_move_cursor(int x, int y)`
Move cursor to specified position.

**Parameters**:
- `x`: Column position (0-based)
- `y`: Row position (0-based)

#### `int output_get_cursor_position(int *x, int *y)`
Get current cursor position.

**Parameters**:
- `x`: Pointer to store x coordinate (can be NULL)
- `y`: Pointer to store y coordinate (can be NULL)

**Returns**: 0 on success, -1 if not supported

#### `void output_save_cursor(void)`
Save current cursor position for later restoration.

#### `void output_restore_cursor(void)`
Restore previously saved cursor position.

#### `void output_set_cursor_visible(int visible)`
Show or hide the cursor.

**Parameters**:
- `visible`: 1 to show cursor, 0 to hide

### Text Output

#### `void output_print(const char *text)`
Print text at current cursor position.

**Parameters**:
- `text`: Null-terminated string to print

#### `void output_print_char(char ch)`
Print a single character at current cursor position.

**Parameters**:
- `ch`: Character to print

#### `void output_printf(const char *format, ...)`
Print formatted text (printf-style).

**Parameters**:
- `format`: Format string
- `...`: Variable arguments

**Example**:
```c
output_printf("Value: %d, Name: %s\n", 42, "test");
```

### Text Styling

#### `void output_set_color(int color)`
Set text foreground color.

**Parameters**:
- `color`: Color code (0-255 for ANSI, 0-7 for NCurses)

#### `void output_set_background_color(int color)`
Set text background color.

**Parameters**:
- `color`: Background color code

#### `void output_set_attributes(int attributes)`
Set text attributes (bold, underline, etc.).

**Parameters**:
- `attributes`: Bitwise OR of attribute flags

**Available Attributes**:
- `ATTR_NORMAL` - Normal text
- `ATTR_BOLD` - Bold text
- `ATTR_DIM` - Dim text
- `ATTR_UNDERLINE` - Underlined text
- `ATTR_BLINK` - Blinking text
- `ATTR_REVERSE` - Reverse video
- `ATTR_STRIKETHROUGH` - Strikethrough text

#### `void output_reset_attributes(void)`
Reset all text attributes to default.

### Scrolling

#### `void output_scroll_up(int lines)`
Scroll screen up by specified number of lines.

**Parameters**:
- `lines`: Number of lines to scroll

#### `void output_scroll_down(int lines)`
Scroll screen down by specified number of lines.

**Parameters**:
- `lines`: Number of lines to scroll

#### `void output_set_scroll_region(int top, int bottom)`
Set scrolling region boundaries.

**Parameters**:
- `top`: Top line of scroll region
- `bottom`: Bottom line of scroll region

## Input API

### Input Management

#### `void input_flush(void)`
Clear input buffer, discarding any pending input.

#### `int input_key_available(void)`
Check if input is available without blocking.

**Returns**: 1 if key available, 0 if no input available

#### `void input_set_echo(int echo)`
Enable or disable input echoing.

**Parameters**:
- `echo`: 1 to enable echo, 0 to disable

#### `void input_set_raw_mode(int raw)`
Enable or disable raw input mode.

**Parameters**:
- `raw`: 1 for raw mode, 0 for cooked mode

#### `void input_set_timeout(int timeout_ms)`
Set timeout for blocking input operations.

**Parameters**:
- `timeout_ms`: Timeout in milliseconds (0 = no timeout)

#### `void input_get_stats(long *chars_read, long *lines_read)`
Get input statistics.

**Parameters**:
- `chars_read`: Pointer to store total characters read
- `lines_read`: Pointer to store total lines read

### Keyboard Input

#### `char input_get_key(void)`
Read a single key from input (blocking).

**Returns**: Character read from input, or 0 if no input available

#### `int input_get_key_timeout(int timeout_ms)`
Read a key with timeout.

**Parameters**:
- `timeout_ms`: Timeout in milliseconds (0 = no timeout)

**Returns**: Character read, 0 if timeout, -1 on error

#### `int input_get_line(char *buffer, int size)`
Read a line of input with editing support.

**Parameters**:
- `buffer`: Buffer to store input line
- `size`: Maximum buffer size

**Returns**: Number of characters read, or -1 on error

#### `int input_get_special_key(int *key)`
Read special keys (function keys, arrow keys, etc.).

**Parameters**:
- `key`: Pointer to store key code

**Returns**: Key type constant

### Mouse Input

#### `void input_enable_mouse(int enable)`
Enable or disable mouse input.

**Parameters**:
- `enable`: 1 to enable mouse, 0 to disable

#### `int input_get_mouse_event(int *x, int *y, int *buttons)`
Read mouse event.

**Parameters**:
- `x`: Pointer to store mouse x coordinate
- `y`: Pointer to store mouse y coordinate
- `buttons`: Pointer to store button state

**Returns**: Mouse event type, 0 if no event

## Console Management API

### Window Control

#### `void ahcon_set_title(const char *title)`
Set console window title.

**Parameters**:
- `title`: Title string

#### `int ahcon_get_title(char *buffer, int size)`
Get current console window title.

**Parameters**:
- `buffer`: Buffer to store title
- `size`: Buffer size

**Returns**: 0 on success, -1 if not supported

#### `int ahcon_set_window_size(int width, int height)`
Set console window size.

**Parameters**:
- `width`: Window width in characters
- `height`: Window height in characters

**Returns**: 0 on success, -1 if not supported

#### `int ahcon_set_window_position(int x, int y)`
Set console window position.

**Parameters**:
- `x`: X coordinate in pixels
- `y`: Y coordinate in pixels

**Returns**: 0 on success, -1 if not supported

### Advanced Features

#### `void ahcon_beep(void)`
Make a beep sound.

#### `int ahcon_set_alternate_screen(int enable)`
Enable or disable alternate screen buffer.

**Parameters**:
- `enable`: 1 to enable, 0 to disable

**Returns**: 0 on success, -1 if not supported

#### `int ahcon_get_capabilities(unsigned int *caps)`
Get console capabilities.

**Parameters**:
- `caps`: Pointer to store capability flags

**Returns**: 0 on success, -1 on error

**Capability Flags**:
- `CAP_COLOR` - Color support
- `CAP_MOUSE` - Mouse input support
- `CAP_RESIZE` - Window resizing support
- `CAP_TITLE` - Title setting support
- `CAP_ICON` - Icon setting support
- `CAP_WINDOW_CONTROL` - Window control support
- `CAP_ALTERNATE_SCREEN` - Alternate screen support
- `CAP_SCROLLING` - Scrolling support
- `CAP_ATTRIBUTES` - Text attributes support
- `CAP_SPECIAL_KEYS` - Special key support

#### `int ahcon_save_state(void)`
Save current console state.

**Returns**: State handle, or -1 on error

#### `int ahcon_restore_state(int state)`
Restore previously saved console state.

**Parameters**:
- `state`: State handle from `ahcon_save_state()`

**Returns**: 0 on success, -1 on error

## Constants and Enums

### Colors
```c
#define COLOR_BLACK     0
#define COLOR_RED       1
#define COLOR_GREEN     2
#define COLOR_YELLOW    3
#define COLOR_BLUE      4
#define COLOR_MAGENTA   5
#define COLOR_CYAN      6
#define COLOR_WHITE     7
```

### Special Keys
```c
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
```

### Function Keys
```c
#define KEY_F1          0x200
#define KEY_F2          0x201
// ... through KEY_F12
#define KEY_F12         0x20B
```

### Mouse Events
```c
#define MOUSE_MOVE      0x01
#define MOUSE_PRESS     0x02
#define MOUSE_RELEASE   0x03
#define MOUSE_SCROLL    0x04
```

### Mouse Buttons
```c
#define MOUSE_LEFT      0x01
#define MOUSE_RIGHT     0x02
#define MOUSE_MIDDLE    0x04
```

## Error Handling

### Return Values
- Functions returning `int`: 0 for success, -1 for error
- Functions returning pointers: NULL on error
- Functions returning `char`: 0 when no input available

### Error Checking Example
```c
if (output_get_screen_size(&width, &height) == -1) {
    fprintf(stderr, "Screen size not available\n");
    // Handle error or use defaults
    width = 80;
    height = 24;
}
```

## Driver-Specific Behavior

### ANSI Driver
- **Colors**: Supports 256 colors (0-255)
- **Cursor**: Standard ANSI escape sequences
- **Compatibility**: Works on most modern terminals
- **Dependencies**: None

### NCurses Driver
- **Colors**: Supports 8 basic colors (0-7)
- **Features**: Advanced window management
- **Compatibility**: Unix-like systems
- **Dependencies**: libncurses

### Memory Driver
- **Output**: Direct memory buffer manipulation
- **Colors**: Implementation-dependent
- **Use Case**: Embedded systems, custom hardware
- **Dependencies**: None

## Code Examples

### Basic Usage
```c
#include "ahcon.h"

int main() {
    ahcon_init();
    
    output_clear();
    output_set_color(COLOR_GREEN);
    output_print("Hello, ahCon!\n");
    
    output_move_cursor(10, 5);
    output_print("Text at position (10,5)");
    
    ahcon_shutdown();
    return 0;
}
```

### Interactive Input
```c
#include "ahcon.h"

int main() {
    ahcon_init();
    
    char name[100];
    output_print("Enter your name: ");
    
    int len = input_get_line(name, sizeof(name));
    if (len > 0) {
        output_printf("Hello, %s!\n", name);
    }
    
    output_print("Press any key to continue...");
    input_get_key();
    
    ahcon_shutdown();
    return 0;
}
```

### Color and Attributes
```c
#include "ahcon.h"

int main() {
    ahcon_init();
    
    // Red text
    output_set_color(COLOR_RED);
    output_print("Red text\n");
    
    // Bold blue text
    output_set_color(COLOR_BLUE);
    output_set_attributes(ATTR_BOLD);
    output_print("Bold blue text\n");
    
    // Reset to normal
    output_reset_attributes();
    output_set_color(COLOR_WHITE);
    output_print("Normal text\n");
    
    ahcon_shutdown();
    return 0;
}
```

### Capability Detection
```c
#include "ahcon.h"

int main() {
    ahcon_init();
    
    unsigned int caps;
    if (ahcon_get_capabilities(&caps) == 0) {
        output_print("Console capabilities:\n");
        
        if (caps & CAP_COLOR) {
            output_print("- Color support\n");
        }
        if (caps & CAP_MOUSE) {
            output_print("- Mouse support\n");
        }
        if (caps & CAP_RESIZE) {
            output_print("- Window resizing\n");
        }
    }
    
    ahcon_shutdown();
    return 0;
}
```

### Non-blocking Input
```c
#include "ahcon.h"

int main() {
    ahcon_init();
    
    output_print("Press any key (or wait 5 seconds)...\n");
    
    if (input_key_available()) {
        char key = input_get_key();
        output_printf("You pressed: %c\n", key);
    } else {
        int key = input_get_key_timeout(5000); // 5 second timeout
        if (key > 0) {
            output_printf("You pressed: %c\n", key);
        } else {
            output_print("Timeout reached\n");
        }
    }
    
    ahcon_shutdown();
    return 0;
}
```

This API documentation provides comprehensive coverage of all ahCon functions with detailed parameters, return values, and practical examples for effective usage.
