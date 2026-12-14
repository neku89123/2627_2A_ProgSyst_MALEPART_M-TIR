
#include <stdlib.h>  
#include <string.h>   
#include <unistd.h>  
#include "utils.h"

int main(void) {
    write_string(WELCOME_MESSAGE);
    write_string(PROMPT);

    //We do not yet have a loop; consequently, after the first prompt, the program stops.

    return EXIT_SUCCESS;
}