#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "utils.h"

//The purpose is to create a read - execute - return to the prompt loop.
int main(void)
{
    char buf[BUF_SIZE];   // User command
    int n;
    int status;           // Exit status of the command, filled by wait()
    pid_t pid;

    write_message(WELCOME_MSG);

    while (1) {
        write_message(PROMPT);

        n = read(STDIN_FILENO, buf, BUF_SIZE - 1);

        // Empty line or end of input: show the prompt again
        if (n <= 1) {
            continue;
        }

        // Replace the '\n' of the Enter key with the end of string
        buf[n - 1] = '\0';

        pid = fork();
        if (pid == 0) {
            execlp(buf, buf, (char *)NULL);
            exit(EXIT_FAILURE);
        }

        // Wait for the end of the command before showing the prompt again
        wait(&status);
    }
    return 0;
}