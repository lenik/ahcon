#include "ahcon.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>

/**
 * Serial Input Driver
 * 
 * Handles input from serial devices (UART, USB-to-serial, etc.).
 * Configurable baud rate and serial parameters.
 */

static int serial_fd = -1;
static int echo_enabled = 1;
static int initialized = 0;
static char device_path[256] = "/dev/ttyUSB0"; // Default device
static int baud_rate = B9600; // Default baud rate

void input_init(void) {
    if (initialized) return;
    
    // Open serial device
    serial_fd = open(device_path, O_RDWR | O_NOCTTY | O_NONBLOCK);
    if (serial_fd == -1) {
        fprintf(stderr, "Failed to open serial device %s: %s\n", device_path, strerror(errno));
        // Fall back to stdin
        serial_fd = STDIN_FILENO;
    } else {
        // Configure serial port
        struct termios tty;
        if (tcgetattr(serial_fd, &tty) != 0) {
            fprintf(stderr, "Error getting serial attributes: %s\n", strerror(errno));
            close(serial_fd);
            serial_fd = STDIN_FILENO;
        } else {
            // Configure serial parameters
            tty.c_cflag &= ~PARENB;   // No parity
            tty.c_cflag &= ~CSTOPB;   // One stop bit
            tty.c_cflag &= ~CSIZE;    // Clear size bits
            tty.c_cflag |= CS8;       // 8 data bits
            tty.c_cflag &= ~CRTSCTS;  // No hardware flow control
            tty.c_cflag |= CREAD | CLOCAL; // Enable reading, ignore modem controls
            
            tty.c_lflag &= ~ICANON;   // Non-canonical mode
            tty.c_lflag &= ~ECHO;     // Disable echo
            tty.c_lflag &= ~ECHOE;    // Disable erasure
            tty.c_lflag &= ~ECHONL;   // Disable new-line echo
            tty.c_lflag &= ~ISIG;     // Disable interpretation of INTR, QUIT and SUSP
            
            tty.c_iflag &= ~(IXON | IXOFF | IXANY); // Turn off software flow ctrl
            tty.c_iflag &= ~(IGNBRK|BRKINT|PARMRK|ISTRIP|INLCR|IGNCR|ICRNL); // Disable special handling
            
            tty.c_oflag &= ~OPOST;    // Prevent special interpretation of output bytes
            tty.c_oflag &= ~ONLCR;    // Prevent conversion of newline to carriage return/line feed
            
            tty.c_cc[VTIME] = 10;     // Wait for up to 1s (10 deciseconds)
            tty.c_cc[VMIN] = 0;       // No minimum characters
            
            // Set baud rate
            cfsetispeed(&tty, baud_rate);
            cfsetospeed(&tty, baud_rate);
            
            if (tcsetattr(serial_fd, TCSANOW, &tty) != 0) {
                fprintf(stderr, "Error setting serial attributes: %s\n", strerror(errno));
                close(serial_fd);
                serial_fd = STDIN_FILENO;
            }
        }
    }
    
    initialized = 1;
}

char input_get_key(void) {
    if (!initialized) input_init();
    
    char ch;
    ssize_t bytes_read = read(serial_fd, &ch, 1);
    
    if (bytes_read == 1) {
        return ch;
    } else if (bytes_read == 0) {
        return 0; // No data available
    } else {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            fprintf(stderr, "Serial read error: %s\n", strerror(errno));
        }
        return 0;
    }
}

int input_key_available(void) {
    if (!initialized) input_init();
    
    fd_set readfds;
    struct timeval timeout;
    
    FD_ZERO(&readfds);
    FD_SET(serial_fd, &readfds);
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    
    return select(serial_fd + 1, &readfds, NULL, NULL, &timeout) > 0;
}

int input_get_line(char *buffer, int size) {
    if (!initialized) input_init();
    if (!buffer || size <= 0) return -1;
    
    int pos = 0;
    char ch;
    
    while (pos < size - 1) {
        ssize_t bytes_read = read(serial_fd, &ch, 1);
        
        if (bytes_read == 1) {
            if (ch == '\n' || ch == '\r') {
                // End of line
                break;
            } else if (ch == '\b' || ch == 0x7F || ch == 0x08) {
                // Backspace
                if (pos > 0) {
                    pos--;
                    if (echo_enabled && serial_fd != STDIN_FILENO) {
                        // Echo backspace to serial port
                        write(serial_fd, "\b \b", 3);
                    }
                }
            } else if (ch >= 32 && ch <= 126) {
                // Printable character
                buffer[pos++] = ch;
                if (echo_enabled && serial_fd != STDIN_FILENO) {
                    // Echo character to serial port
                    write(serial_fd, &ch, 1);
                }
            }
            // Ignore other control characters
        } else if (bytes_read == 0) {
            // No data available, continue waiting
            usleep(10000); // Sleep 10ms to avoid busy waiting
        } else {
            if (errno != EAGAIN && errno != EWOULDBLOCK) {
                fprintf(stderr, "Serial read error: %s\n", strerror(errno));
                break;
            }
            usleep(10000); // Sleep 10ms and retry
        }
    }
    
    buffer[pos] = '\0';
    
    if (echo_enabled && serial_fd != STDIN_FILENO) {
        // Echo newline
        write(serial_fd, "\r\n", 2);
    }
    
    return pos;
}

void input_set_echo(int echo) {
    echo_enabled = echo;
}

void input_shutdown(void) {
    if (initialized && serial_fd != STDIN_FILENO && serial_fd != -1) {
        close(serial_fd);
        serial_fd = -1;
    }
    initialized = 0;
}

/* ========== SERIAL-SPECIFIC CONFIGURATION ========== */

/**
 * Set the serial device path
 * @param path Path to serial device (e.g., "/dev/ttyUSB0", "/dev/ttyS0")
 * @return 0 on success, -1 if already initialized
 */
int input_set_serial_device(const char *path) {
    if (initialized) return -1; // Cannot change after initialization
    
    if (path && strlen(path) < sizeof(device_path)) {
        strcpy(device_path, path);
        return 0;
    }
    return -1;
}

/**
 * Set the serial baud rate
 * @param baud Baud rate (e.g., 9600, 115200)
 * @return 0 on success, -1 if already initialized or invalid baud rate
 */
int input_set_serial_baud(int baud) {
    if (initialized) return -1; // Cannot change after initialization
    
    // Convert integer baud rate to termios constant
    switch (baud) {
        case 9600:   baud_rate = B9600; break;
        case 19200:  baud_rate = B19200; break;
        case 38400:  baud_rate = B38400; break;
        case 57600:  baud_rate = B57600; break;
        case 115200: baud_rate = B115200; break;
        default: return -1; // Unsupported baud rate
    }
    
    return 0;
}
