#include <string.h>
#include <unistd.h>
#include "reader.h"

int read_command(char *command) {
    int length = read(STDIN_FILENO, command, CMD_MAX_SIZE);
    if (length > 0) {
        command[length - 1] = '\0';
    }
    return length;
}

int is_exit_command(char *command) {
    return strncmp(command, EXIT_CMD, sizeof(EXIT_CMD)) == 0;
}