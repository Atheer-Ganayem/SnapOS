#include "../internal/syscall.h"
#include <sys/syscall.h>

long fork() {
  return __syscall0(SYS_FORK);
}