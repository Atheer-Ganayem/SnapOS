#include <sys/wait.h>
#include <sys/syscall.h>
#include "../../internal/syscall.h"
#include <stddef.h>

uint32_t wait4(uint32_t pid, int* wstat, int options, struct rusage* rusage) {
  return __syscall4(SYS_WAIT4, pid, wstat, options, rusage);
}


uint32_t wait(int* wstat) {
  return wait4(-1, wstat, 0, NULL);
}