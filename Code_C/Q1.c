#include <stdlib.h>   // for EXIT_SUCCESS
#include "utils.h"

/* The purpose is to display a welcome message followed by a simple prompt. */

int main(void) {
    write_message(WELCOME_MSG);
    write_message(PROMPT);

    // No loop yet, so the program stops after the first prompt
    return EXIT_SUCCESS;
}