#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>
#include "display.h"

void display_welcome(void) {
    write(STDOUT_FILENO, WELCOME_MSG, strnlen(WELCOME_MSG, sizeof(WELCOME_MSG)));
}

void display_prompt(void) {
    write(STDOUT_FILENO, PROMPT, strnlen(PROMPT, sizeof(PROMPT)));
}

void display_bye(void) {
    write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof(BYE_MSG)));
}

void display_status_prompt(int status, long elapsed_ms) {
    char prompt[PROMPT_MAX_SIZE];

    if (WIFEXITED(status)) {
        snprintf(prompt, PROMPT_MAX_SIZE, "enseash [exit:%d|%ldms] %% ", WEXITSTATUS(status), elapsed_ms);
    } else if (WIFSIGNALED(status)) {
        snprintf(prompt, PROMPT_MAX_SIZE, "enseash [sign:%d|%ldms] %% ", WTERMSIG(status), elapsed_ms);
    }

    write(STDOUT_FILENO, prompt, strnlen(prompt, PROMPT_MAX_SIZE));
}