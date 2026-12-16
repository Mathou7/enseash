#include <stdlib.h>
#include <string.h>
#include "reader.h"
#include "parser.h"
#include "executor.h"
#include "display.h"

int main(void) {
    char *command = malloc(CMD_MAX_SIZE * sizeof(char));
    char **args = malloc(ARGS_MAX * sizeof(char *));
    char **pipe_args = malloc(ARGS_MAX * sizeof(char *));

    display_welcome();

    display_prompt();

    while (1) {

        if (read_command(command) <= 0) {
            break;
        }

        if (is_exit_command(command)) {
            break;
        }

        char *input_file;
        char *output_file;

        long elapsed_ms;
        int status;

        char *pipe_position = strchr(command, PIPE_SYMBOL);

        if (pipe_position != NULL) {
            *pipe_position = '\0';
            parse_command(command, args, &input_file, &output_file);
            parse_command(pipe_position + 1, pipe_args, &input_file, &output_file);

            if (args[0] == NULL || pipe_args[0] == NULL) {
                display_prompt();
                continue;
            }
            status = execute_pipe(args, pipe_args, &elapsed_ms);
        } else {
            parse_command(command, args, &input_file, &output_file);
            if (args[0] == NULL) {
                display_prompt();
                continue;
            }
            
            status = execute_command(args, input_file, output_file, &elapsed_ms);
        }   
        
        display_status_prompt(status, elapsed_ms);
        
    }
    
    display_bye();
    free(pipe_args);
    free(args);
    free(command);
    return EXIT_SUCCESS;
}