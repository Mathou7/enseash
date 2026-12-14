#ifndef DISPLAY_H
#define DISPLAY_H

#define WELCOME_MSG "Bienvenue dans le Shell ENSEA.\nPour quitter, tapez 'exit'.\n"
#define PROMPT "enseash % "
#define BYE_MSG "Bye bye...\n"
#define PROMPT_MAX_SIZE 64

void display_welcome(void);
void display_prompt(void);
void display_bye(void);
void display_status_prompt(int status, long elapsed_ms);

#endif