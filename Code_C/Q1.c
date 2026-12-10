
#include <stdlib.h>  
#include <string.h>   
#include <unistd.h>  

#define WELCOME_MESSAGE "Welcome to ENSEA Shell.\nType 'exit' to quit.\n"
#define PROMPT "enseash % "
#define MESSAGE_MAX_SIZE 1024

/* Write a null-terminated string to stdout, exit on failure. */
void write_string(const char *message) {
    size_t length = strnlen(message, MESSAGE_MAX_SIZE);

    if (write(STDOUT_FILENO, message, length) == -1) {
        exit(EXIT_FAILURE);
    }
}

int main(void) {
    write_string(WELCOME_MESSAGE);
    write_string(PROMPT);

    return EXIT_SUCCESS;
}