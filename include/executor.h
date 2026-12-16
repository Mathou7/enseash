#ifndef EXECUTOR_H
#define EXECUTOR_H

#include <sys/stat.h>

#define MS_PER_SEC 1000
#define NS_PER_MS 1000000

#define FILE_PERMISSIONS (S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)

int execute_command(char **args, char *input_file, char *output_file, long *elapsed_ms);
int execute_pipe(char **left_args, char **right_args, long *elapsed_ms);

#endif