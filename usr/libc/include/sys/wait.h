#ifndef _SYS_WAIT_H
#define _SYS_WAIT_H

#include <stdint.h>

struct rusage {};
uint32_t wait4(uint32_t pid, int* wstat, int options, struct rusage* rusage);
uint32_t wait(int* wstat);

#endif