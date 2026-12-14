#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <time.h>
#include "command.h"


int read_command(char *command) {
    int length = read(STDIN_FILENO, command, CMD_MAX_SIZE);
    if (length > 0) {
        command[length - 1] = '\0';
    }
    return length;
}

int execute_command(char **args, long *elapsed_ms) {
    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    pid_t pid = fork();

    if (pid < 0) {
        peerror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        execvp(args[0], args);
        exit(EXIT_FAILURE);
    }

    int status;
    wait(&status);

    clock_gettime(CLOCK_MONOTONIC, &end);

    *elapsed_ms = (end.tv_sec - start.tv_sec) * MS_PER_SEC + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;

    return status;
}

int is_exit_command(char *command) {
    return strncmp(command, EXIT_CMD, sizeof(EXIT_CMD)) == 0;
}

void parse_command(char *command, char **args) {
    int i = 0;
    char *word = strtok(command, SEPARATORS);

    while (word != NULL && i < ARGS_MAX - 1) {
        args[i] = word;
        i++;
        word = strtok(NULL, SEPARATORS);
    }
    args[i] = NULL;
}