#!/bin/bash

# ahCon Test Runner Script
# Provides easy interface for running tests with different driver combinations

set -e

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Default values
OUTPUT_DRIVER="ansi"
INPUT_DRIVER="ansi"
VERBOSE=0
CLEAN_AFTER=0

# Function to print colored output
print_status() {
    echo -e "${BLUE}[INFO]${NC} $1"
}

print_success() {
    echo -e "${GREEN}[SUCCESS]${NC} $1"
}

print_error() {
    echo -e "${RED}[ERROR]${NC} $1"
}

print_warning() {
    echo -e "${YELLOW}[WARNING]${NC} $1"
}

# Function to show usage
show_usage() {
    echo "ahCon Test Runner"
    echo "Usage: $0 [OPTIONS] [TEST_SUITE]"
    echo ""
    echo "Options:"
    echo "  -o, --output DRIVER    Set output driver (ansi, ncurses, memory)"
    echo "  -i, --input DRIVER     Set input driver (ansi, readline, serial, string)"
    echo "  -v, --verbose          Enable verbose output"
    echo "  -c, --clean            Clean after tests"
    echo "  -a, --all              Run all driver combinations"
    echo "  -h, --help             Show this help"
    echo ""
    echo "Test Suites:"
    echo "  output_ansi            Test ANSI output driver"
    echo "  input_ansi             Test ANSI input driver"
    echo "  output_memory          Test Memory output driver"
    echo "  console_api            Test console API functions"
    echo "  (no suite)             Run all tests"
    echo ""
    echo "Examples:"
    echo "  $0                                    # Run all tests with default drivers"
    echo "  $0 -o memory -i string               # Test with memory output and string input"
    echo "  $0 -a                                # Test all driver combinations"
    echo "  $0 output_ansi                       # Run only ANSI output tests"
    echo "  $0 -o ncurses -i readline -v         # Verbose testing with full-featured drivers"
}

# Function to check if driver is available
check_driver_availability() {
    local driver_type=$1
    local driver_name=$2
    
    case $driver_name in
        "ncurses")
            if ! pkg-config --exists ncurses 2>/dev/null; then
                print_warning "NCurses library not found. Install with: sudo apt-get install libncurses5-dev"
                return 1
            fi
            ;;
        "readline")
            if ! pkg-config --exists readline 2>/dev/null; then
                print_warning "Readline library not found. Install with: sudo apt-get install libreadline-dev"
                return 1
            fi
            ;;
    esac
    return 0
}

# Function to run tests with specific drivers
run_test_combination() {
    local output_driver=$1
    local input_driver=$2
    local test_suite=$3
    
    print_status "Testing with OUTPUT_DRIVER=$output_driver INPUT_DRIVER=$input_driver"
    
    # Check driver availability
    if ! check_driver_availability "output" "$output_driver"; then
        print_error "Skipping test due to missing output driver: $output_driver"
        return 1
    fi
    
    if ! check_driver_availability "input" "$input_driver"; then
        print_error "Skipping test due to missing input driver: $input_driver"
        return 1
    fi
    
    # Build and run tests
    if [ -n "$test_suite" ]; then
        make -f Makefile.test test_runner OUTPUT_DRIVER=$output_driver INPUT_DRIVER=$input_driver
        ./test_runner $test_suite
    else
        make -f Makefile.test test OUTPUT_DRIVER=$output_driver INPUT_DRIVER=$input_driver
    fi
    
    local exit_code=$?
    
    if [ $CLEAN_AFTER -eq 1 ]; then
        make -f Makefile.test test-clean
    fi
    
    return $exit_code
}

# Function to run all driver combinations
run_all_combinations() {
    local test_suite=$1
    local failed_combinations=()
    
    print_status "Running tests with all driver combinations..."
    
    # Test combinations
    combinations=(
        "ansi ansi"
        "ansi string"
        "memory ansi"
        "memory string"
    )
    
    # Add ncurses combinations if available
    if check_driver_availability "output" "ncurses"; then
        combinations+=("ncurses ansi")
        if check_driver_availability "input" "readline"; then
            combinations+=("ncurses readline")
        fi
    fi
    
    for combo in "${combinations[@]}"; do
        read -r out_driver in_driver <<< "$combo"
        echo ""
        print_status "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "="
        
        if ! run_test_combination "$out_driver" "$in_driver" "$test_suite"; then
            failed_combinations+=("$out_driver+$in_driver")
        fi
    done
    
    echo ""
    print_status "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "=" "="
    
    if [ ${#failed_combinations[@]} -eq 0 ]; then
        print_success "All driver combinations passed!"
        return 0
    else
        print_error "Failed combinations: ${failed_combinations[*]}"
        return 1
    fi
}

# Parse command line arguments
while [[ $# -gt 0 ]]; do
    case $1 in
        -o|--output)
            OUTPUT_DRIVER="$2"
            shift 2
            ;;
        -i|--input)
            INPUT_DRIVER="$2"
            shift 2
            ;;
        -v|--verbose)
            VERBOSE=1
            shift
            ;;
        -c|--clean)
            CLEAN_AFTER=1
            shift
            ;;
        -a|--all)
            run_all_combinations "$2"
            exit $?
            ;;
        -h|--help)
            show_usage
            exit 0
            ;;
        -*)
            print_error "Unknown option: $1"
            show_usage
            exit 1
            ;;
        *)
            TEST_SUITE="$1"
            shift
            ;;
    esac
done

# Validate drivers
valid_output_drivers=("ansi" "ncurses" "memory")
valid_input_drivers=("ansi" "readline" "serial" "string")

if [[ ! " ${valid_output_drivers[@]} " =~ " ${OUTPUT_DRIVER} " ]]; then
    print_error "Invalid output driver: $OUTPUT_DRIVER"
    print_error "Valid options: ${valid_output_drivers[*]}"
    exit 1
fi

if [[ ! " ${valid_input_drivers[@]} " =~ " ${INPUT_DRIVER} " ]]; then
    print_error "Invalid input driver: $INPUT_DRIVER"
    print_error "Valid options: ${valid_input_drivers[*]}"
    exit 1
fi

# Run the tests
print_status "ahCon Test Runner"
print_status "=================="

if ! run_test_combination "$OUTPUT_DRIVER" "$INPUT_DRIVER" "$TEST_SUITE"; then
    print_error "Tests failed!"
    exit 1
else
    print_success "All tests passed!"
    exit 0
fi
