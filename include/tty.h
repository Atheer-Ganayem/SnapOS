#ifndef TTY_H
#define TTY_H

#include <stdint.h>

#define TTY_BUF_SIZE 512ULL
#define TTY_BOUNCE_BUF_SIZE 128ULL

struct file;
struct tty_struct;
extern struct file* tty0_file;
extern struct tty_struct* tty0;

void tty_push_char(struct tty_struct* tty, char input);

int tty_init();

int tty_set_fg(struct tty_struct* tty, uint32_t new_fg_pid);


#endif