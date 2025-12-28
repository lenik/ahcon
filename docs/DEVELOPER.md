# ahCon Developer Documentation

## Table of Contents
- [Development Environment Setup](#development-environment-setup)
- [Architecture Overview](#architecture-overview)
- [Adding New Drivers](#adding-new-drivers)
- [Build System](#build-system)
- [Testing Framework](#testing-framework)
- [Code Style Guidelines](#code-style-guidelines)
- [Debugging Guide](#debugging-guide)
- [Contributing](#contributing)

## Development Environment Setup

### Prerequisites
```bash
# Ubuntu/Debian
sudo apt-get install build-essential libncurses5-dev libreadline-dev

# CentOS/RHEL
sudo yum install gcc make ncurses-devel readline-devel

# macOS
brew install ncurses readline
```

### Building from Source
```bash
git clone <repository-url>
cd ahcon

# Build with default drivers
make

# Build with specific drivers
make OUTPUT_DRIVER=ncurses INPUT_DRIVER=readline

# Build and run tests
make test

# Build example program
make example
```

## Architecture Overview

### Core Design Principles

1. **Separated Architecture**: Output and input drivers are completely independent
2. **Driver Abstraction**: Uniform API regardless of implementation
3. **Minimal Core**: Core library has no external dependencies
4. **Extensible**: Easy to add new drivers without modifying existing code

### Directory Structure
```
src/
├── ahcon.c              # Core API implementation
├── ahcon_mgmt.c         # Management and utility functions
├── output_ansi.c        # ANSI terminal output driver
├── output_ncurses.c     # NCurses output driver
├── output_memory.c      # Memory buffer output driver
├── input_ansi.c         # ANSI terminal input driver
├── input_readline.c     # GNU Readline input driver
├── input_serial.c       # Serial device input driver
├── input_string.c       # String buffer input driver
└── test_*.c             # Test suite files
```

### Driver Interface

Each driver must implement a standard interface:

**Output Driver Interface:**
```c
void output_init(void);
void output_shutdown(void);
void output_clear(void);
void output_print(const char *text);
void output_move_cursor(int x, int y);
void output_set_color(int color);
// ... additional functions
```

**Input Driver Interface:**
```c
void input_init(void);
void input_shutdown(void);
char input_get_key(void);
int input_get_line(char *buffer, int size);
int input_key_available(void);
// ... additional functions
```

## Adding New Drivers

### Creating a New Output Driver

1. **Create the driver file**: `src/output_mydriver.c`

```c
#include "../include/ahcon.h"
#include <stdio.h>

// Driver-specific state
static int initialized = 0;

void output_init(void) {
    if (initialized) return;
    
    // Initialize your driver here
    
    initialized = 1;
}

void output_shutdown(void) {
    if (!initialized) return;
    
    // Cleanup your driver here
    
    initialized = 0;
}

void output_clear(void) {
    // Implement screen clearing
}

void output_print(const char *text) {
    // Implement text output
}

void output_move_cursor(int x, int y) {
    // Implement cursor positioning
}

void output_set_color(int color) {
    // Implement color setting
}

// Implement all other required functions...
```

2. **Update the Makefiles**:

In `Makefile` and `Makefile.test`:
```makefile
ifeq ($(OUTPUT_DRIVER),mydriver)
    OUTPUT_SRC = src/output_mydriver.c
    OUTPUT_LIBS = -lmydriver  # if external library needed
endif
```

3. **Add tests**: Create tests in `src/test_output_mydriver.c`

4. **Update documentation**: Add driver to README and this document

### Creating a New Input Driver

Follow similar steps for input drivers, implementing the input interface functions.

## Build System

### Makefile Structure

The build system uses two main Makefiles:
- `Makefile` - Main library and example building
- `Makefile.test` - Test suite building

### Driver Selection

Drivers are selected at compile time using make variables:
```bash
make OUTPUT_DRIVER=ansi INPUT_DRIVER=readline
```

### Build Targets

**Main Makefile:**
- `all` / `static` - Build static library
- `shared` - Build shared library  
- `example` - Build example program
- `clean` - Clean build artifacts
- `install` - Install system-wide
- `test` - Run tests

**Test Makefile:**
- `test` - Run all tests
- `test-all` - Test all driver combinations
- `test-clean` - Clean test artifacts
- `test-output-ansi` - Test specific driver

## Testing Framework

### Test Structure

The testing framework is custom-built and lightweight:

```c
#include "test_framework.h"

static void test_my_function(void) {
    TEST_START("test_my_function");
    
    // Setup
    some_init();
    
    // Test and assertions
    int result = my_function(42);
    ASSERT_EQ(42, result);
    ASSERT_TRUE(result > 0);
    
    // Cleanup
    some_cleanup();
    
    TEST_END();
}

void register_my_tests(void) {
    register_test("test_my_function", test_my_function);
}
```

### Available Assertions

- `ASSERT_EQ(expected, actual)` - Integer equality
- `ASSERT_STR_EQ(expected, actual)` - String equality
- `ASSERT_TRUE(condition)` - Boolean true
- `ASSERT_FALSE(condition)` - Boolean false
- `ASSERT_NOT_NULL(ptr)` - Pointer non-null
- `ASSERT_NULL(ptr)` - Pointer null

### Running Tests

```bash
# Run all tests
make test

# Run specific test suite
./test_runner output_ansi

# Test specific driver combination
make test OUTPUT_DRIVER=memory INPUT_DRIVER=string

# Use advanced test runner
./run_tests.sh -a  # All combinations
./run_tests.sh -o ncurses -i readline -v  # Verbose
```

## Code Style Guidelines

### Naming Conventions

- **Functions**: `snake_case` (e.g., `output_clear`, `input_get_key`)
- **Variables**: `snake_case` (e.g., `buffer_size`, `is_initialized`)
- **Constants**: `UPPER_SNAKE_CASE` (e.g., `MAX_BUFFER_SIZE`)
- **Macros**: `UPPER_SNAKE_CASE` (e.g., `ASSERT_EQ`)

### Function Organization

Group related functions together:
```c
/* --- Display Management --- */
void output_clear(void);
void output_clear_line(int line);

/* --- Text Output --- */
void output_print(const char *text);
void output_print_char(char ch);
```

### Error Handling

- Return `-1` for errors, `0` for success where applicable
- Use `NULL` returns for pointer functions on error
- Document error conditions in function comments

### Memory Management

- Always pair `init()` with `shutdown()` calls
- Check for double initialization/shutdown
- Free all allocated memory in shutdown functions
- Use static variables for driver state when possible

## Debugging Guide

### Common Build Issues

**Missing Libraries:**
```bash
# Check if libraries are available
pkg-config --exists ncurses readline

# Install missing dependencies
sudo apt-get install libncurses5-dev libreadline-dev
```

**Linker Errors:**
```bash
# Ensure proper library naming
ls -la lib*.a  # Should show libahcon.a

# Check library path
make clean && make VERBOSE=1
```

**Header Issues:**
```bash
# Verify include paths
gcc -E -Iinclude src/example.c | grep ahcon.h
```

### Runtime Debugging

**Enable Debug Output:**
```c
#define DEBUG 1
#ifdef DEBUG
    printf("Debug: %s\n", message);
#endif
```

**Test Individual Components:**
```bash
# Test specific functionality
./test_runner output_ansi
./test_runner input_ansi
./test_runner console_api
```

**Memory Debugging:**
```bash
# Use valgrind for memory issues
valgrind --leak-check=full ./example
valgrind --leak-check=full ./test_runner
```

### Driver-Specific Debugging

**ANSI Driver:**
- Check terminal ANSI support: `echo -e "\033[31mRed Text\033[0m"`
- Verify escape sequences in output

**NCurses Driver:**
- Check NCurses installation: `pkg-config --modversion ncurses`
- Test NCurses directly: `echo -e "#include <ncurses.h>\nint main(){initscr();endwin();}" | gcc -xc - -lncurses`

**Memory Driver:**
- Add debug prints to show buffer state
- Verify buffer bounds checking

## Contributing

### Development Workflow

1. **Fork and Clone**
```bash
git clone <your-fork-url>
cd ahcon
```

2. **Create Feature Branch**
```bash
git checkout -b feature/new-driver
```

3. **Make Changes**
- Follow code style guidelines
- Add comprehensive tests
- Update documentation

4. **Test Thoroughly**
```bash
make test-all  # Test all driver combinations
./run_tests.sh -a  # Advanced testing
```

5. **Commit and Push**
```bash
git add .
git commit -m "feat: add new driver support"
git push origin feature/new-driver
```

6. **Create Pull Request**

### Code Review Checklist

- [ ] All tests pass
- [ ] New functionality has tests
- [ ] Documentation updated
- [ ] Code follows style guidelines
- [ ] No memory leaks (valgrind clean)
- [ ] Cross-platform compatibility considered
- [ ] Backward compatibility maintained

### Release Process

1. Update version in `debian/changelog`
2. Update documentation
3. Run full test suite on multiple platforms
4. Create git tag
5. Build and test Debian packages
6. Create GitHub release

## Performance Considerations

### Output Drivers
- Minimize system calls in tight loops
- Buffer output when possible
- Consider terminal capabilities

### Input Drivers
- Implement non-blocking reads efficiently
- Handle input buffering appropriately
- Respect timeout settings

### Memory Usage
- Use static allocation where possible
- Minimize dynamic allocations
- Clean up resources promptly

## Platform-Specific Notes

### Linux
- Full driver support
- Standard POSIX compliance
- Package manager integration

### macOS
- NCurses may need Homebrew installation
- Terminal.app has good ANSI support
- Consider macOS-specific terminal features

### Windows
- ANSI support requires Windows 10+
- Consider Windows Console API for native support
- MinGW/MSYS2 for compilation

### Embedded Systems
- Memory driver optimized for resource constraints
- Consider ROM vs RAM usage
- Minimize external dependencies

This developer documentation provides the foundation for contributing to and extending the ahCon library. For specific API details, see `docs/API.md`.
