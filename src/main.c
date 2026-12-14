#include <stdlib.h>
#include "command.h"
#include "display.h"

int main(void) {
    char *command = malloc(CMD_MAX_SIZE * sizeof(char));
    char **args = malloc(ARGS_MAX * sizeof(char *));

    display_welcome();

    display_prompt();

    while (1) {

        if (read_command(command) <= 0) {
            break;
        }

        if (is_exit_command(command)) {
            break;
        }

        parse_command(command, args);
        if (args[0] == NULL) {
            display_prompt();
            continue;
        }

        long elapsed_ms;
        int status = execute_command(args, &elapsed_ms);
        display_status_prompt(status, elapsed_ms);
    }
    
    display_bye();
    free(args);
    free(command);
    return EXIT_SUCCESS;
}