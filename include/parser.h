#ifndef PARSER_H
#define PARSER_H

#define ARGS_MAX 16
#define SEPARATORS " "

#define REDIRECT_IN  "<"
#define REDIRECT_OUT ">"
#define PIPE_SYMBOL  '|'

void parse_command(char *command, char **args, char **input_file, char **output_file);

#endif