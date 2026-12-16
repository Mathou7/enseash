#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include "executor.h"

static void redirect_to_file(char *file, int flags, int target_fd) {
    int fd = open(file, flags, FILE_PERMISSIONS);
    if (fd == -1) {
        perror(file);
        exit(EXIT_FAILURE);
    }
    dup2(fd, target_fd);
    close(fd);
}

static long elapsed_ms_between(struct timespec start, struct timespec end) {
    return (end.tv_sec - start.tv_sec) * MS_PER_SEC + (end.tv_nsec - start.tv_nsec) / NS_PER_MS;
}

int execute_command(char **args, char *input_file, char *output_file, long *elapsed_ms) {
    struct timespec start, end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        if (input_file != NULL) {
            redirect_to_file(input_file, O_RDONLY, STDIN_FILENO);
        }
        if (output_file != NULL) {
            redirect_to_file(output_file, O_WRONLY | O_CREAT | O_TRUNC, STDOUT_FILENO);
        }
        execvp(args[0], args);
        exit(EXIT_FAILURE);
    }

    int status;
    wait(&status);

    clock_gettime(CLOCK_MONOTONIC, &end);

    *elapsed_ms = elapsed_ms_between(start, end);

    return status;
}

