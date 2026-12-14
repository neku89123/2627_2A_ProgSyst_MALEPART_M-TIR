#include <stdio.h>      // for snprintf
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>     // for read, fork, execlp
#include "utils.h"

// Q4 prompts, without the duration (added in Q5)
#define PROMPT_EXIT_Q4 "enseash [exit:%d] %% "   // %% displays the % character
#define PROMPT_SIGN_Q4 "enseash [sign:%d] %% "   // %% displays the % character

/* The purpose is to display in the prompt the exit code or the signal of the previous command. */

// Build the prompt from the exit status of the previous command
static void build_prompt_q4(char *prompt, int status)
{
    // The command exited normally: display its exit code
    if (WIFEXITED(status)) {
        snprintf(prompt, MAX_MSG_SIZE, PROMPT_EXIT_Q4, WEXITSTATUS(status));   // snprintf writes to the string without displaying it, unlike printf
    }
    // The command was killed by a signal: display the signal number
    else if (WIFSIGNALED(status)) {
        snprintf(prompt, MAX_MSG_SIZE, PROMPT_SIGN_Q4, WTERMSIG(status));
    }
}

int main(void)
{
    char buf[BUF_SIZE];                   // User command
    char prompt[MAX_MSG_SIZE] = PROMPT;   // Simple prompt until a command has been run
    int n;
    int status;                           // Exit status of the command, filled by wait()
    pid_t pid;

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

        // "exit" command: sizeof includes the '\0', so only "exit" exactly is recognized
        if (strncmp(buf, EXIT_CMD, sizeof(EXIT_CMD)) == 0) {
            break;
        }

        pid = fork();
        if (pid == 0) {
            execlp(buf, buf, (char *)NULL);
            exit(EXIT_FAILURE);   // Reached only if the command does not exist
        }

        // Wait for the end of the command before showing the prompt again
        wait(&status);
        build_prompt_q4(prompt, status);   // Update the prompt, displayed at the start of the next iteration
    }

    write_message(BYE_MSG);
    return 0;
}