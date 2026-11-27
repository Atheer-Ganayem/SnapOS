#include <stdlib.h>
#include "../internal/syscall.h"
#include <sys/syscall.h>

void exit(int exit_code) {
  __syscall1(SYS_EXIT, exit_code);
}