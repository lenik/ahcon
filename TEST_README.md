# ahCon Test Suite

This directory contains a comprehensive test suite for the ahCon portable console API library.

## Overview

The test suite is designed to validate all components of the ahCon library across different driver combinations:

- **Output Drivers**: ANSI Terminal, NCurses, Memory Direct Access
- **Input Drivers**: ANSI Terminal, GNU Readline, Serial Device, String Buffer

## Test Structure

### Test Framework
- `test_framework.h` - Custom lightweight testing framework
- `test_framework.c` - Framework implementation with test registration and reporting

### Test Files
- `test_main.c` - Main test runner and suite registration
- `test_output_ansi.c` - Tests for ANSI output driver
- `test_input_ansi.c` - Tests for ANSI input driver  
- `test_output_memory.c` - Tests for Memory output driver
- `test_input_string.c` - Tests for String input driver
- `test_console_api.c` - Tests for high-level console API functions

### Build System
- `Makefile.test` - Dedicated test build system
- `run_tests.sh` - Convenient test runner script with driver selection

## Running Tests

### Quick Start
```bash
# Run all tests with default drivers (ANSI output + ANSI input)
make test

# Run tests with specific drivers
make test OUTPUT_DRIVER=memory INPUT_DRIVER=string

# Run all driver combinations
make test-all
```

### Using the Test Runner Script
```bash
# Make script executable (if not already)
chmod +x run_tests.sh

# Run all tests with default drivers
./run_tests.sh

# Test specific driver combination
./run_tests.sh -o memory -i string

# Test all combinations
./run_tests.sh -a

# Run specific test suite
./run_tests.sh output_ansi
./run_tests.sh console_api

# Verbose output with cleanup
./run_tests.sh -v -c
```

### Manual Test Execution
```bash
# Build test executable
make -f Makefile.test test_runner OUTPUT_DRIVER=ansi INPUT_DRIVER=ansi

# Run all tests
./test_runner

# Run specific test suite
./test_runner output_ansi
./test_runner input_ansi
./test_runner output_memory
./test_runner console_api
```

## Test Coverage

### Output Driver Tests
- **Initialization/Shutdown**: Basic driver lifecycle
- **Display Management**: Screen clearing, cursor positioning
- **Text Output**: Character and string printing
- **Styling**: Color setting, text attributes
- **Advanced Features**: Cursor save/restore, scrolling

### Input Driver Tests
- **Initialization/Shutdown**: Basic driver lifecycle
- **Key Input**: Single character and line input
- **Input Control**: Echo settings, raw mode, timeouts
- **Buffer Management**: Input flushing, availability checking
- **Statistics**: Input tracking and reporting

### Console API Tests
- **Lifecycle Management**: Combined init/shutdown operations
- **Window Control**: Title setting, window operations
- **Capabilities**: Feature detection and reporting
- **State Management**: Save/restore console state
- **Advanced Features**: Alternate screen, beep functionality

## Driver Combinations Tested

The test suite validates these driver combinations:

| Output Driver | Input Driver | Status | Notes |
|---------------|--------------|--------|-------|
| ANSI | ANSI | ✓ | Default combination |
| ANSI | String | ✓ | Good for automated testing |
| Memory | ANSI | ✓ | Embedded-friendly output |
| Memory | String | ✓ | Full embedded combination |
| NCurses | ANSI | ✓ | Requires ncurses library |
| NCurses | Readline | ✓ | Requires ncurses + readline |

## Test Framework Features

### Assertions
- `ASSERT_EQ(expected, actual)` - Integer equality
- `ASSERT_STR_EQ(expected, actual)` - String equality
- `ASSERT_TRUE(condition)` - Boolean true
- `ASSERT_FALSE(condition)` - Boolean false
- `ASSERT_NOT_NULL(ptr)` - Pointer non-null
- `ASSERT_NULL(ptr)` - Pointer null

### Test Structure
```c
static void test_example_function(void) {
    TEST_START("test_example_function");
    
    // Test setup
    some_init();
    
    // Test execution and assertions
    int result = some_function(42);
    ASSERT_EQ(42, result);
    
    // Test cleanup
    some_cleanup();
    
    TEST_END();
}
```

### Test Registration
```c
void register_my_tests(void) {
    register_test("test_example_function", test_example_function);
    // ... more test registrations
}
```

## Dependencies

### Required
- GCC or compatible C compiler
- Standard C library
- POSIX-compatible system (for some tests)

### Optional (for specific drivers)
- **NCurses**: `sudo apt-get install libncurses5-dev`
- **Readline**: `sudo apt-get install libreadline-dev`

## Troubleshooting

### Build Issues
- **Missing libraries**: Install required development packages
- **Compilation errors**: Check driver availability and compiler flags
- **Linker errors**: Ensure correct library linking order

### Test Failures
- **Driver not available**: Install missing libraries or skip driver-specific tests
- **Platform differences**: Some tests may behave differently on various systems
- **Timing issues**: Input/output tests may be sensitive to system timing

### Common Solutions
```bash
# Clean and rebuild
make test-clean
make test

# Test specific combination
./run_tests.sh -o ansi -i ansi -v

# Check available libraries
pkg-config --list-all | grep -E "(ncurses|readline)"
```

## Contributing Tests

When adding new tests:

1. Follow the existing naming convention: `test_[component]_[function].c`
2. Use the provided test framework macros
3. Register tests in the appropriate registration function
4. Update this README with new test descriptions
5. Test with multiple driver combinations

### Example New Test File
```c
#include "test_framework.h"
#include "ahcon.h"

static void test_new_feature(void) {
    TEST_START("test_new_feature");
    
    // Your test code here
    
    TEST_END();
}

void register_new_feature_tests(void) {
    register_test("test_new_feature", test_new_feature);
}
```

## Integration with CI/CD

The test suite is designed to work well with continuous integration:

```bash
# Exit code 0 on success, non-zero on failure
./run_tests.sh

# Test all combinations for comprehensive validation
./run_tests.sh -a

# Generate test reports (future enhancement)
./run_tests.sh --report=junit
```
