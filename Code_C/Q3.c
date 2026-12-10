#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define BYE_MSG "Bye bye...\n"
#define EXIT_CMD "exit"
#define MAX_MSG_SIZE 256
#define BUF_SIZE 128


static void write_message(const char *message)
{
    write(STDOUT_FILENO, message, strnlen(message, MAX_MSG_SIZE));
}

int main(void)
{
    char buf[BUF_SIZE];
    int n;
    int status;
    pid_t pid;

    write_message(WELCOME_MSG);

    while (1) {
        write_message(PROMPT);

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

        
        pid = fork();
        if (pid == 0) {
            execlp(buf, buf, (char *)NULL);
            exit(EXIT_FAILURE);   
        }

      
        wait(&status);
    }

    write_message(BYE_MSG);
    return 0;
}