#ifndef _SYS_SYSCALL_H
#define _SYS_SYSCALL_H

#define __NR_read   0
#define __NR_write  1
#define __NR_OPEN   2
#define __NR_FORK   3
#define __NR_EXIT   4
#define __NR_WAIT4   5

#define SYS_read    __NR_read
#define SYS_write   __NR_write
#define SYS_OPEN    __NR_OPEN
#define SYS_FORK    __NR_FORK
#define SYS_EXIT    __NR_EXIT
#define SYS_WAIT4    __NR_WAIT4

#endif