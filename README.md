# ahCon: Portable Console API with Separated Output/Input

ahCon is a portable console API that **separates output (text/graphics) and input (keyboard)** functionality, allowing different combinations of drivers for maximum flexibility. This design enables you to mix and match output and input drivers based on your specific needs.

## Features

- **Separated Architecture**: Independent output and input driver selection
- **Flexible Combinations**: Mix ANSI output with Readline input, NCurses output with Serial input, etc.
- **Multiple Output Drivers**: ANSI Terminal, NCurses, Memory Direct Access
- **Multiple Input Drivers**: ANSI (with ^H backspace), GNU Readline, Serial Device, String Buffer
- **Simple Interface**: Easy-to-use functions for common console operations
- **Cross-Platform**: Works on Linux, macOS, Windows, and embedded systems

## Supported Drivers

### Output Drivers

#### 1. ANSI Terminal (Default)
- Uses standard ANSI escape codes for display control
- Compatible with most modern terminals
- Works on Linux, macOS, and Windows 10+
- Lightweight with no external dependencies

#### 2. NCurses
- Advanced terminal management using the NCurses library
- Robust functionality with window management and color support
- Requires NCurses library to be installed
- Best for Unix-like systems with full-screen applications

#### 3. Memory Direct Access
- Direct memory buffer manipulation
- Suitable for embedded systems or custom display hardware
- No external dependencies
- Provides additional utility functions for buffer access

### Input Drivers

#### 1. ANSI Terminal (Default)
- Standard terminal input with ^H backspace support
- Line editing with backspace handling
- Works on most Unix-like systems
- No external dependencies

#### 2. GNU Readline
- Advanced line editing with history and tab completion
- Command history management
- Sophisticated editing capabilities
- Requires GNU Readline library

#### 3. Serial Device
- Input from serial devices (UART, USB-to-serial)
- Configurable baud rate and serial parameters
- Suitable for embedded systems or remote terminals
- No external dependencies beyond serial device access

#### 4. String Buffer
- Input from pre-configured string buffers
- Useful for automated testing and scripted input
- Memory-based input for embedded systems
- Supports loading input from files

## API Reference

### Output API
```c
void output_init(void);                     // Initialize output driver
void output_clear(void);                    // Clear screen
void output_set_color(int color);           // Set text color (0-255 ANSI, 0-7 NCurses)
void output_move_cursor(int x, int y);      // Move cursor to position
void output_print(const char *text);        // Print text at cursor
void output_print_char(char ch);            // Print single character
int output_get_cursor_position(int *x, int *y); // Get cursor position
void output_shutdown(void);                 // Cleanup output driver
```

### Input API
```c
void input_init(void);                      // Initialize input driver
char input_get_key(void);                   // Read single key
int input_key_available(void);              // Check if key available (non-blocking)
int input_get_line(char *buffer, int size); // Read line with editing support
void input_set_echo(int echo);              // Enable/disable echo
void input_shutdown(void);                  // Cleanup input driver
```

### Convenience API
```c
void ahcon_init(void);                    // Initialize both output and input
void ahcon_shutdown(void);                // Shutdown both drivers
```

## Building

### Quick Start
```bash
# Build with default drivers (ANSI output + ANSI input)
make

# Build example program
make example

# Run the example
./example
```

### Driver Selection
```bash
# Build with specific output and input drivers
make OUTPUT_DRIVER=ansi INPUT_DRIVER=ansi          # Default combination
make OUTPUT_DRIVER=ncurses INPUT_DRIVER=readline   # Full-featured combination
make OUTPUT_DRIVER=memory INPUT_DRIVER=string      # Embedded/testing combination
make OUTPUT_DRIVER=ansi INPUT_DRIVER=serial        # Terminal output + serial input
```

### Build Targets
- `make` or `make static` - Build static library
- `make shared` - Build shared library
- `make example` - Build example program
- `make clean` - Remove build artifacts
- `make install` - Install system-wide (requires sudo)
- `make help` - Show all available options

## Usage Examples

### Basic Usage with Separated API
```c
#include "ahcon.h"

int main() {
    // Initialize both output and input drivers
    ahcon_init();
    
    output_clear();
    output_print("Hello, ahCon with Separated API!\n");
    
    output_set_color(2); // Green
    output_print("This text is colored!\n");
    
    output_move_cursor(10, 5);
    output_print("Text at specific position");
    
    ahcon_shutdown();
    return 0;
}
```

### Interactive Program with Separated API
```c
#include "ahcon.h"

int main() {
    ahcon_init();
    
    output_print("Enter your name: ");
    char name[100];
    int len = input_get_line(name, sizeof(name));
    
    if (len >= 0) {
        output_print("Hello, ");
        output_print(name);
        output_print("!\n");
    }
    
    output_print("Press any key to exit...");
    input_get_key();
    
    ahcon_shutdown();
    return 0;
}
```

### Advanced Usage - Different Driver Combinations
```c
#include "ahcon.h"

int main() {
    // Initialize drivers separately if needed
    output_init();  // Uses selected output driver
    input_init();   // Uses selected input driver
    
    // Disable echo for password input
    input_set_echo(0);
    output_print("Password: ");
    char password[100];
    input_get_line(password, sizeof(password));
    input_set_echo(1);
    
    output_print("\nThank you!\n");
    
    output_shutdown();
    input_shutdown();
    return 0;
}
```

### Compilation
```bash
# With default drivers (ANSI output + ANSI input)
gcc -o myapp myapp.c -L. -lconsole

# With NCurses output + Readline input
gcc -o myapp myapp.c -L. -lconsole -lncurses -lreadline

# With Memory output + String input
gcc -o myapp myapp.c -L. -lconsole
```

## Installation

### System-wide Installation
```bash
make install
```

This installs:
- Library: `/usr/local/lib/ahcon.a`
- Header: `/usr/local/include/ahcon.h`

### Manual Installation
Copy `ahcon.h` and the built library to your project directory.

## Dependencies

### ANSI Driver
- No external dependencies
- Standard C library only

### NCurses Driver
- NCurses library required
- Install on Ubuntu/Debian: `sudo apt-get install libncurses5-dev`
- Install on CentOS/RHEL: `sudo yum install ncurses-devel`
- Install on macOS: `brew install ncurses`

### Memory Driver
- No external dependencies
- Standard C library only

## Platform Support

| Platform | ANSI | NCurses | Memory |
|----------|------|---------|--------|
| Linux    | ✓    | ✓       | ✓      |
| macOS    | ✓    | ✓       | ✓      |
| Windows  | ✓    | ✗       | ✓      |
| Embedded | ✗    | ✗       | ✓      |

## Color Codes

### ANSI Driver
- Supports 256 colors (0-255)
- Standard colors: 0=black, 1=red, 2=green, 3=yellow, 4=blue, 5=magenta, 6=cyan, 7=white

### NCurses Driver
- Supports 8 basic colors (0-7)
- 0=black, 1=red, 2=green, 3=yellow, 4=blue, 5=magenta, 6=cyan, 7=white

### Memory Driver
- Color support depends on implementation
- Default implementation ignores color settings

## Troubleshooting

### Build Issues
- **NCurses not found**: Install NCurses development package
- **Linker errors**: Ensure correct driver libraries are linked

### Runtime Issues
- **Colors not working**: Check terminal color support
- **Input not responsive**: Ensure `ahcon_init()` is called first
- **Cursor positioning off**: Verify terminal size and coordinates

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Test with all three drivers
5. Submit a pull request

## License

This project is released under the MIT License. See LICENSE file for details.

## Examples

The `example.c` file demonstrates all ahCon features:
- Basic text output
- Cursor movement
- Color support
- User input handling
- Screen clearing

Run `make example` to build and test the functionality.
