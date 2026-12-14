#ifndef UTILS_H
#define UTILS_H

#include <time.h>       // for struct timespec

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define PROMPT_EXIT "enseash [exit:%d|%ldms] %% "   // %% displays the % character
#define PROMPT_SIGN "enseash [sign:%d|%ldms] %% "   // %% displays the % character
#define BYE_MSG "Bye bye...\n"
#define EXIT_CMD "exit"
#define MAX_MSG_SIZE 256
#define BUF_SIZE 128
#define MS_BY_S 1000
#define NS_BY_MS 1000000
#define MAX_ARG 64       // Maximum number of words
#define SEPARATOR " "    // Separator between the words of the command
#define WRITE_TO ">"     // Redirect output to a file
#define READ_FROM "<"    // Redirect input from a file
#define FILE_MODE 0644   // Permissions of the created file: read and write for the owner, read for others

// Write a message to standard output
void write_message(const char *message);

// Return the elapsed time between start and end, in ms
long time_elapsed(struct timespec start, struct timespec end);

// Split the line into words and store them in args. Return the number of words
int split(char *line, char *args[]);

// Handle '>' and '<' redirections in the child, before execvp
void redirections(char *arg[]);

// Build the prompt from the exit status and the duration (in ms) of the previous command
void build_prompt(char *prompt, int status, long duration);

#endif