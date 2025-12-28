### **ahCon: Portable Console API and Implementations**

**ahCon** is a portable, simple console driver API designed for text-mode applications. It abstracts the underlying terminal management systems, providing a unified interface for interacting with the console. This allows developers to write portable console applications without worrying about platform-specific differences in terminal handling.

ahCon offers a lightweight interface for operations such as text output, cursor manipulation, input handling, and basic styling (e.g., text color, bold, underline). The library provides three implementations for console drivers:

1. **ANSI Terminal** (default)
2. **NCurses** (for Unix-like systems)
3. **Memory Direct Access** (for environments where direct memory manipulation is required, e.g., embedded systems)

---

### **Core API**

The **ahCon API** consists of simple functions to handle console text rendering, input handling, and other terminal operations. The abstraction provided by **ahCon** ensures that the same code can run on different platforms with minimal changes.

### **1. Console API Overview**

```c
// Initialize the console driver.
void ahcon_init(void);

// Clear the console screen.
void ahcon_clear(void);

// Set text color.
void ahcon_set_color(int color); // Pass color code (e.g., 0-255)

// Move the cursor to (x, y) position.
void ahcon_move_cursor(int x, int y);

// Print text at the current cursor position.
void ahcon_print(const char *text);

// Read a single key from the console.
char ahcon_get_key(void);

// Read a line of input.
void ahcon_get_line(char *buffer, int size);

// Shutdown the console driver (cleanup).
void ahcon_shutdown(void);
```

---

### **2. Driver Implementations**

#### **2.1 ANSI Terminal Implementation**

The **ANSI Terminal** implementation is based on the standard **ANSI escape codes**, which are widely supported in modern terminal emulators. This implementation is simple and portable across most platforms, such as Linux, macOS, and Windows (with ANSI support enabled).

**Key Features**:

* Basic text output with ANSI escape sequences for color and cursor movement.
* Compatible with most Unix-like systems and Windows terminals (Windows 10 and above).

```c
void ahcon_init(void) {
    // No special initialization needed for ANSI Terminal.
}

void ahcon_clear(void) {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen.
}

void ahcon_set_color(int color) {
    printf("\033[38;5;%dm", color); // Set text color using ANSI 256 colors.
}

void ahcon_move_cursor(int x, int y) {
    printf("\033[%d;%dH", y, x); // Move cursor to (x, y) using ANSI escape code.
}

void ahcon_print(const char *text) {
    printf("%s", text); // Print text as is.
}

char ahcon_get_key(void) {
    char ch;
    scanf("%c", &ch); // Read a single character from standard input.
    return ch;
}

void ahcon_get_line(char *buffer, int size) {
    fgets(buffer, size, stdin); // Read a full line of text.
}

void ahcon_shutdown(void) {
    // No cleanup required for ANSI Terminal implementation.
}
```

#### **2.2 NCurses Implementation**

The **NCurses** implementation is designed for systems that support **NCurses** (a widely used library on Unix-like systems) for advanced terminal I/O and text-based UI features. This implementation provides robust functionality, such as window management, input handling, and screen redrawing.

**Key Features**:

* Provides advanced terminal management (windows, colors, input handling).
* Requires the **NCurses** library, which is commonly available on Unix-like systems.

```c
#include <ncurses.h>

void ahcon_init(void) {
    initscr();           // Initialize NCurses
    raw();               // Disable line buffering
    keypad(stdscr, TRUE); // Enable keypad for function keys
    noecho();            // Disable automatic echoing of input
}

void ahcon_clear(void) {
    clear(); // Clear the screen using NCurses
    refresh(); // Refresh the screen to apply changes
}

void ahcon_set_color(int color) {
    // NCurses supports 8 basic colors (use 0-7 for colors).
    start_color();
    init_pair(1, color, COLOR_BLACK); // Initialize color pair
    attron(COLOR_PAIR(1)); // Enable color pair
}

void ahcon_move_cursor(int x, int y) {
    move(y, x);  // Move cursor to (x, y) using NCurses function
}

void ahcon_print(const char *text) {
    printw(text);  // Print text to the screen using NCurses
    refresh();     // Refresh the screen to apply changes
}

char ahcon_get_key(void) {
    return getch();  // Get a single key from the user using NCurses
}

void ahcon_get_line(char *buffer, int size) {
    echo();           // Enable echoing for user input
    mvgetstr(0, 0, buffer); // Get string from user input
    noecho();          // Disable echoing after getting the input
}

void ahcon_shutdown(void) {
    endwin();  // End NCurses session and clean up
}
```

#### **2.3 Memory Direct Access Implementation**

The **Memory Direct Access** implementation is designed for embedded systems or environments where the program can directly manipulate memory buffers, such as systems with no standard terminal I/O. This implementation is useful for systems without support for ANSI or NCurses.

**Key Features**:

* Direct manipulation of video memory or framebuffer.
* Supports custom memory buffers or display hardware interfaces.

```c
#include <stdint.h>

// Memory buffer where the console content will be rendered
#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24
static char screen_buffer[SCREEN_HEIGHT][SCREEN_WIDTH];

// Helper function to write to the memory directly
void write_to_buffer(int x, int y, char ch) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) return;
    screen_buffer[y][x] = ch;
}

void ahcon_init(void) {
    // Initialize screen buffer (clear it)
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            screen_buffer[y][x] = ' ';
        }
    }
}

void ahcon_clear(void) {
    // Clear the screen buffer
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            write_to_buffer(x, y, ' ');
        }
    }
}

void ahcon_set_color(int color) {
    // Memory direct access doesn't support colors inherently; this can be customized for specific systems
}

void ahcon_move_cursor(int x, int y) {
    // This can be extended based on specific memory manipulation capabilities of the system.
}

void ahcon_print(const char *text) {
    // Print text into the screen buffer
    int x = 0, y = 0;
    while (*text != '\0') {
        if (x >= SCREEN_WIDTH) {
            x = 0;
            y++;
        }
        if (y >= SCREEN_HEIGHT) break;
        write_to_buffer(x++, y, *text++);
    }
}

char ahcon_get_key(void) {
    // In memory direct access mode, this would typically need a custom input method
    return getchar();  // Fallback to standard input
}

void ahcon_get_line(char *buffer, int size) {
    // Simple implementation for reading a line
    fgets(buffer, size, stdin);  // Fallback to standard input for line reading
}

void ahcon_shutdown(void) {
    // No shutdown required for memory buffer-based display
}
```

---

### **3. Final Integration**

You can integrate **ahCon** in a project by including the header file `ahcon.h` and linking against the appropriate implementation based on your target platform. Here's how the integration would look:

1. **Create Console Object**:
   Choose an implementation based on the platform. For example, use the `ANSI Terminal` on a Unix-like system, `NCurses` on Linux, or `Memory Direct Access` for embedded systems.

2. **Use the Console API**:
   Use the **ahCon API** functions to perform text output, input handling, and screen management.

3. **Cross-Platform Compatibility**:
   Ensure the correct console implementation is linked at compile time based on the target system.

---

### **Conclusion**

**ahCon** is a lightweight, portable console API designed to work across various platforms, providing basic console functionality such as text output, cursor movement, color support, and input handling. The three implementations (ANSI Terminal, NCurses, and Memory Direct Access) ensure compatibility with different systems and use cases. Whether developing for embedded systems, Unix-like systems, or Windows, **ahCon** offers a simple interface for managing console-based text applications.

