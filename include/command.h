#ifndef COMMAND_H
#define COMMAND_H

#define CMD_MAX_SIZE 128
#define EXIT_CMD "exit"

#define MS_PER_SEC 1000
#define NS_PER_MS 1000000

#define ARGS_MAX 16
#define SEPARATORS " "


int read_command(char *command);
int is_exit_command(char *command);
int execute_command(char **args, long *elapsed_ms);
void parse_command(char *command, char **args);

#endif