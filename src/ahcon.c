#include "ahcon.h"

/**
 * Console Convenience Functions
 * 
 * Provides the convenience API that initializes and manages both
 * output and input drivers together.
 */

void ahcon_init(void) {
    output_init();
    input_init();
}

void ahcon_shutdown(void) {
    output_shutdown();
    input_shutdown();
}
