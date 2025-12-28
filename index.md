# ahCon: Portable Console API - AI Assistant Index

## Project Overview

**ahCon** is a portable console API library written in C that provides a **separated output/input driver architecture** for maximum flexibility across different platforms and use cases.

### Key Concept: Separated Architecture

Unlike traditional console libraries that tightly couple input and output, ahCon allows you to **mix and match** different drivers:
- **Output Drivers**: ANSI Terminal, NCurses, Memory Direct Access
- **Input Drivers**: ANSI Terminal, GNU Readline, Serial Device, String Buffer

This enables combinations like:
- NCurses output + Readline input (full-featured desktop)
- Memory output + String input (embedded systems)
- ANSI output + Serial input (remote terminals)

## Quick Reference for AI Assistants

### Project Structure
```
ahcon/
├── src/                    # All C source files
│   ├── ahcon.c            # Core library functions
│   ├── ahcon_mgmt.c       # Management and utility functions
│   ├── output_*.c         # Output driver implementations
│   ├── input_*.c          # Input driver implementations
│   ├── example.c          # Example program
│   └── test_*.c           # Comprehensive test suite (41+ tests)
├── include/
│   └── ahcon.h            # Main API header (455 lines, well-documented)
├── docs/                  # Documentation
├── debian/                # Debian packaging
├── Makefile               # Main build system
├── Makefile.test          # Test build system
└── run_tests.sh           # Test runner script
```

### Build System
```bash
# Build library with specific drivers
make OUTPUT_DRIVER=ansi INPUT_DRIVER=ansi          # Default
make OUTPUT_DRIVER=ncurses INPUT_DRIVER=readline   # Full-featured
make OUTPUT_DRIVER=memory INPUT_DRIVER=string      # Embedded

# Run tests
make test                  # Test current drivers
make test-all             # Test all combinations
./run_tests.sh -a         # Advanced test runner

# Build example
make example
```

### Core API Functions

**Initialization:**
- `ahcon_init()` / `ahcon_shutdown()` - Initialize/cleanup both drivers
- `output_init()` / `input_init()` - Initialize drivers separately

**Output Functions:**
- `output_clear()` - Clear screen
- `output_print(text)` - Print text
- `output_move_cursor(x, y)` - Position cursor
- `output_set_color(color)` - Set text color

**Input Functions:**
- `input_get_key()` - Read single character
- `input_get_line(buffer, size)` - Read line with editing
- `input_key_available()` - Non-blocking key check

### Driver Combinations Matrix

| Output | Input | Use Case | Dependencies |
|--------|-------|----------|-------------|
| ANSI | ANSI | Default, portable | None |
| ANSI | String | Automated testing | None |
| Memory | ANSI | Embedded with terminal | None |
| Memory | String | Full embedded | None |
| NCurses | ANSI | Advanced display | libncurses |
| NCurses | Readline | Full-featured desktop | libncurses, libreadline |

### Test Coverage
- **41+ comprehensive tests** covering all major functionality
- **Driver-specific validation** for each combination
- **Cross-platform compatibility** testing
- **Memory safety** and **error handling** verification

### Platform Support
- **Linux**: Full support (all drivers)
- **macOS**: Full support (all drivers)  
- **Windows**: ANSI and Memory drivers
- **Embedded**: Memory driver optimized

### Key Files for AI Understanding

1. **`include/ahcon.h`** - Complete API reference with detailed comments
2. **`src/ahcon.c`** - Core implementation
3. **`README.md`** - User-facing documentation
4. **`docs/DEVELOPER.md`** - Development guidelines
5. **`docs/API.md`** - Detailed API documentation
6. **`TEST_README.md`** - Testing framework documentation

### Common Tasks for AI Assistants

**Adding New Drivers:**
1. Create `src/output_newdriver.c` or `src/input_newdriver.c`
2. Add driver selection in both Makefiles
3. Add tests in appropriate test file
4. Update documentation

**Debugging Build Issues:**
- Check driver availability: `pkg-config --exists ncurses readline`
- Verify include paths: `-Iinclude` for public headers
- Library linking: `-lahcon` (requires `libahcon.a`)

**Testing Specific Functionality:**
```bash
./test_runner output_ansi    # Test ANSI output only
./test_runner console_api    # Test high-level API
make test OUTPUT_DRIVER=memory INPUT_DRIVER=string
```

### Architecture Principles

1. **Separation of Concerns**: Output and input are completely independent
2. **Driver Abstraction**: Uniform API regardless of underlying implementation
3. **Minimal Dependencies**: Core library has no external dependencies
4. **Cross-Platform**: Write once, run anywhere with appropriate drivers
5. **Testability**: Comprehensive test coverage with mock capabilities

### Recent Changes (Commit 3f2969f)
- Restructured to standard C library layout (`src/`, `include/`)
- Fixed naming from `cansole` to `ahcon` throughout
- Added comprehensive test suite
- Created Debian packaging
- Proper library naming conventions (`libahcon.a`)

This index provides AI assistants with the essential context needed to understand, modify, and extend the ahCon library effectively.
