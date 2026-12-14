#include <stdio.h>      // for snprintf
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>       // for clock_gettime and struct timespec
#include <fcntl.h>      // for open and the O_... flags
#include "utils.h"


//The purpose is to handle redirections of stdin and stdout with '<' and '>'.

int main(void)
{
    char buf[BUF_SIZE];                   // User command
    char prompt[MAX_MSG_SIZE] = PROMPT;   // Simple prompt until a command has been run
    char *arg[MAX_ARG];
    int n;
    int status;                           // Exit status of the command, filled by wait()
    int arg_count;
    pid_t pid;
    struct timespec start;                // Time just before the command is launched
    struct timespec end;                  // Time just after the command has finished

    write_message(WELCOME_MSG);

    while (1) {
        write_message(prompt);

        n = read(STDIN_FILENO, buf, BUF_SIZE - 1);

        // Ctrl+D or read error: leave the shell
        if (n <= 0) {
            write_message("\n");   // Go to a new line, since Ctrl+D does not add one
            break;
        }

        // Empty line: show the prompt again
        if (n == 1) {
            continue;
        }

        // Replace the '\n' of the Enter key with the end of string
        buf[n - 1] = '\0';

        // Split the command into words
        arg_count = split(buf, arg);

        // The line only contains spaces: show the prompt again
        if (arg_count == 0) {
            continue;
        }

        // "exit" command: compare the first word, to accept spaces before or after "exit".
        // sizeof includes the '\0', so only "exit" exactly is recognized
        if (strncmp(arg[0], EXIT_CMD, sizeof(EXIT_CMD)) == 0) {
            break;
        }

        clock_gettime(CLOCK_MONOTONIC, &start);   // Start the timer just before the command is launched

        pid = fork();
        if (pid == 0) {
            redirections(arg);
            // v: the arguments are given in an array; p: the command is searched for in the PATH
            execvp(arg[0], arg);
            exit(EXIT_FAILURE);   // Reached only if execvp failed
        }

        // Wait for the end of the command before showing the prompt again
        wait(&status);
        clock_gettime(CLOCK_MONOTONIC, &end);   // Stop the timer just after the command has finished
        build_prompt(prompt, status, time_elapsed(start, end));   // Update the prompt, displayed at the start of the next iteration
    }

    write_message(BYE_MSG);
    return 0;
}