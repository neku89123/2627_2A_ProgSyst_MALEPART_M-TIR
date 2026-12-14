#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <time.h>

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define PROMPT_EXIT "enseash [exit:%d|%ldms] %% "
#define PROMPT_SIGN "enseash [sign:%d|%ldms] %% "
#define BYE_MSG "Bye bye...\n"
#define EXIT_CMD "exit"
#define MAX_MSG_SIZE 256
#define BUF_SIZE 128
#define MS_BY_S 1000
#define NS_BY_MS 1000000

static void write_message(const char *message)
{
    write(STDOUT_FILENO, message, strnlen(message, MAX_MSG_SIZE));
}

static long time_elapsed(struct timespec start, struct timespec end)
{
    return (end.tv_sec - start.tv_sec) * MS_BY_S
         + (end.tv_nsec - start.tv_nsec) / NS_BY_MS;
}

static void build_prompt(char *prompt, int status, long duration)
{
    if (WIFEXITED(status)) {
        snprintf(prompt, MAX_MSG_SIZE, PROMPT_EXIT, WEXITSTATUS(status), duration);
    } else if (WIFSIGNALED(status)) {
        snprintf(prompt, MAX_MSG_SIZE, PROMPT_SIGN, WTERMSIG(status), duration);
    }
}

int main(void)
{
    char buf[BUF_SIZE];
    char prompt[MAX_MSG_SIZE] = PROMPT;
    int n;
    int status;
    pid_t pid;
    struct timespec start;
    struct timespec end;

    write_message(WELCOME_MSG);

    while (1) {
        write_message(prompt);

        n = read(STDIN_FILENO, buf, BUF_SIZE - 1);

        if (n <= 0) {
            write_message("\n");
            break;
        }

        if (n == 1) {
            continue;
        }

        buf[n - 1] = '\0';

        if (strncmp(buf, EXIT_CMD, sizeof(EXIT_CMD)) == 0) {
            break;
        }

        clock_gettime(CLOCK_MONOTONIC, &start);

        pid = fork();
        if (pid == 0) {
            execlp(buf, buf, (char *)NULL);
            exit(EXIT_FAILURE);
        }

        wait(&status);
        clock_gettime(CLOCK_MONOTONIC, &end);
        build_prompt(prompt, status, time_elapsed(start, end));
    }

    write_message(BYE_MSG);
    return 0;
}