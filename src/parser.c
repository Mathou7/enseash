#include <string.h>
#include "parser.h"

void parse_command(char *command, char **args, char **input_file, char **output_file) {
    int i = 0;
    char *word = strtok(command, SEPARATORS);

    *input_file = NULL;
    *output_file = NULL;

    while (word != NULL && i < ARGS_MAX - 1) {
        if (strncmp(word, REDIRECT_IN, sizeof(REDIRECT_IN)) == 0) {
            *input_file = strtok(NULL, SEPARATORS);    /* next word is the file */
        } else if (strncmp(word, REDIRECT_OUT, sizeof(REDIRECT_OUT)) == 0) {
            *output_file = strtok(NULL, SEPARATORS);
        } else {
            args[i] = word;
            i++;
        }
        word = strtok(NULL, SEPARATORS);
    }
    args[i] = NULL;
}