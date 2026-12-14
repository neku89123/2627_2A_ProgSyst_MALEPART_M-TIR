#include <stdio.h>      // for snprintf
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <fcntl.h>      // for open and the O_... flags
#include "utils.h"

void write_message(const char *message)
{
    write(STDOUT_FILENO, message, strnlen(message, MAX_MSG_SIZE));
}

long time_elapsed(struct timespec start, struct timespec end)
{
    // Add the difference in seconds to the difference in ns, both converted into ms
    return (end.tv_sec - start.tv_sec) * MS_BY_S
         + (end.tv_nsec - start.tv_nsec) / NS_BY_MS;
}

int split(char *line, char *args[])
{
    int count = 0;
    char *word;

    word = strtok(line, SEPARATOR);   // First call: give the string to split
    while (word != NULL && count < MAX_ARG - 1) {
        args[count] = word;
        count++;
        word = strtok(NULL, SEPARATOR);   // Next calls: NULL to continue in the same string
    }
    args[count] = NULL;
    return count;
}

/*
 Handle '>' and '<': open() opens the file after the symbol,
 dup2() connects it to standard output ('>') or standard input ('<'),
 then fd is closed and the symbol is removed for execvp.
 */
void redirections(char *arg[])
{
    for (int i = 0; arg[i] != NULL; i++) {
        if (strncmp(arg[i], WRITE_TO, sizeof(WRITE_TO)) == 0) {
            char *filename = arg[i + 1];   // The file name is the word that follows the symbol

            // No file name after the symbol: the child stops without executing the command
            if (filename == NULL) {
                write_message("Missing file name after >\n");
                exit(EXIT_FAILURE);
            }

            int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, FILE_MODE);   // Write only; created if missing, truncated if it exists

            // The file cannot be opened: the command is not executed
            if (fd == -1) {
                write_message("Cannot open file\n");
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDOUT_FILENO);   // Standard output now points to the file
            close(fd);                 // fd is no longer needed: standard output already points to the file

            arg[i] = NULL;             // Cut the array: execvp will see neither the symbol nor the file name
        }
        else if (strncmp(arg[i], READ_FROM, sizeof(READ_FROM)) == 0) {
            char *filename = arg[i + 1];

            if (filename == NULL) {
                write_message("Missing file name after <\n");
                exit(EXIT_FAILURE);
            }

            int fd = open(filename, O_RDONLY);   // Read only: the file must already exist, it is neither created nor emptied
            if (fd == -1) {
                write_message("Cannot open file\n");
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDIN_FILENO);   // Standard input now reads from the file
            close(fd);

            arg[i] = NULL;
        }
    }
}

void build_prompt(char *prompt, int status, long duration)
{
    // The command exited normally: display its exit code
    if (WIFEXITED(status)) {
        snprintf(prompt, MAX_MSG_SIZE, PROMPT_EXIT, WEXITSTATUS(status), duration);   // snprintf writes to the string without displaying it, unlike printf
    }
    // The command was killed by a signal: display the signal number
    else if (WIFSIGNALED(status)) {
        snprintf(prompt, MAX_MSG_SIZE, PROMPT_SIGN, WTERMSIG(status), duration);
    }
}
