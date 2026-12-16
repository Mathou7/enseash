#ifndef READER_H
#define READER_H

#define CMD_MAX_SIZE 128
#define EXIT_CMD "exit"

int read_command(char *command);
int is_exit_command(char *command);

#endif