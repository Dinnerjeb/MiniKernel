#ifndef SHELL_H
#define SHELL_H

#include <stddef.h>

/* Komut buffer boyutu */
#define SHELL_BUFFER_SIZE 128

/* Fonksiyonlar */
void shell_init(void);
void shell_run(void);
void shell_print_prompt(void);
void shell_process_command(const char* cmd);

#endif /* SHELL_H */