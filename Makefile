# ahCon Makefile
# Supports building with separate output and input drivers

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = 

# Default drivers (can be overridden: make OUTPUT_DRIVER=ncurses INPUT_DRIVER=readline)
OUTPUT_DRIVER ?= ansi
INPUT_DRIVER ?= ansi

# Output driver settings
ifeq ($(OUTPUT_DRIVER),ansi)
    OUTPUT_SRC = src/output_ansi.c
    OUTPUT_LIBS = 
endif

ifeq ($(OUTPUT_DRIVER),ncurses)
    OUTPUT_SRC = src/output_ncurses.c
    OUTPUT_LIBS = -lncurses
endif

ifeq ($(OUTPUT_DRIVER),memory)
    OUTPUT_SRC = src/output_memory.c
    OUTPUT_LIBS = 
endif

# Input driver settings
ifeq ($(INPUT_DRIVER),ansi)
    INPUT_SRC = src/input_ansi.c
    INPUT_LIBS = 
endif

ifeq ($(INPUT_DRIVER),readline)
    INPUT_SRC = src/input_readline.c
    INPUT_LIBS = -lreadline
endif

ifeq ($(INPUT_DRIVER),serial)
    INPUT_SRC = src/input_serial.c
    INPUT_LIBS = 
endif

ifeq ($(INPUT_DRIVER),string)
    INPUT_SRC = src/input_string.c
    INPUT_LIBS = 
endif

# Library name
LIBNAME = ahcon
STATIC_LIB = lib$(LIBNAME).a
SHARED_LIB = lib$(LIBNAME).so

# Source files
SOURCES = $(OUTPUT_SRC) $(INPUT_SRC) src/ahcon.c src/ahcon_mgmt.c
OBJECTS = $(SOURCES:.c=.o)
DRIVER_LIBS = $(OUTPUT_LIBS) $(INPUT_LIBS)

# Example program
EXAMPLE = example
EXAMPLE_SRC = src/example.c

.PHONY: all static shared example clean install uninstall help test test-all test-clean

# Default target
all: static

# Build static library
static: $(STATIC_LIB)

$(STATIC_LIB): $(OBJECTS)
	ar rcs $@ $^
	@echo "Built static library: $@ (driver: $(DRIVER))"

# Build shared library
shared: $(SHARED_LIB)

$(SHARED_LIB): $(OBJECTS)
	$(CC) -shared -fPIC $(LDFLAGS) -o $@ $^ $(DRIVER_LIBS)
	@echo "Built shared library: $@ (driver: $(DRIVER))"

# Build object files
%.o: %.c include/ahcon.h
	$(CC) $(CFLAGS) -Iinclude -fPIC -c $< -o $@

# Build example program
example: $(EXAMPLE)

$(EXAMPLE): $(EXAMPLE_SRC) $(STATIC_LIB)
	$(CC) $(CFLAGS) -Iinclude -o $@ $< -L. -lahcon $(DRIVER_LIBS)
	@echo "Built example program: $@ (output: $(OUTPUT_DRIVER), input: $(INPUT_DRIVER))"

# Clean build artifacts
clean:
	rm -f src/*.o *.a *.so $(EXAMPLE)
	@echo "Cleaned build artifacts"

# Install library (requires sudo)
install: static
	install -d /usr/local/lib /usr/local/include
	install -m 644 $(STATIC_LIB) /usr/local/lib/
	install -m 644 include/ahcon.h /usr/local/include/
	@echo "Installed $(LIBNAME) to /usr/local"

# Uninstall library (requires sudo)
uninstall:
	rm -f /usr/local/lib/$(STATIC_LIB)
	rm -f /usr/local/lib/$(SHARED_LIB)
	rm -f /usr/local/include/ahcon.h
	@echo "Uninstalled $(LIBNAME) from /usr/local"

# Show help
help:
	@echo "ahCon Build System - Separated Output/Input Drivers"
	@echo ""
	@echo "Targets:"
	@echo "  all      - Build static library (default)"
	@echo "  static   - Build static library"
	@echo "  shared   - Build shared library"
	@echo "  example  - Build example program"
	@echo "  clean    - Remove build artifacts"
	@echo "  install  - Install library system-wide"
	@echo "  uninstall- Remove installed library"
	@echo "  help     - Show this help"
	@echo "  test     - Run tests with current drivers"
	@echo "  test-all - Run tests with all driver combinations"
	@echo "  test-clean - Clean test artifacts"
	@echo ""
	@echo "Output Drivers (set with OUTPUT_DRIVER=name):"
	@echo "  ansi     - ANSI Terminal (default)"
	@echo "  ncurses  - NCurses library"
	@echo "  memory   - Memory Direct Access"
	@echo ""
	@echo "Input Drivers (set with INPUT_DRIVER=name):"
	@echo "  ansi     - ANSI Terminal with ^H backspace (default)"
	@echo "  readline - GNU Readline library"
	@echo "  serial   - Serial device input"
	@echo "  string   - String buffer input"
	@echo ""
	@echo "Examples:"
	@echo "  make                                    # ANSI output + ANSI input"
	@echo "  make OUTPUT_DRIVER=ncurses              # NCurses output + ANSI input"
	@echo "  make INPUT_DRIVER=readline              # ANSI output + Readline input"
	@echo "  make OUTPUT_DRIVER=memory INPUT_DRIVER=string # Memory output + String input"
	@echo "  make example OUTPUT_DRIVER=ncurses INPUT_DRIVER=readline # Full-featured example"

# Test targets
test:
	$(MAKE) -f Makefile.test test OUTPUT_DRIVER=$(OUTPUT_DRIVER) INPUT_DRIVER=$(INPUT_DRIVER)

test-all:
	$(MAKE) -f Makefile.test test-all

test-clean:
	$(MAKE) -f Makefile.test test-clean
