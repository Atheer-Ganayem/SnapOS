#ifndef SYSCALL_H
#define SYSCALL_H

#include <stddef.h>
#include <types.h>

long sys_read(unsigned int fd, void* buf, size_t count);
long sys_write(unsigned int fd, const char* buf, size_t count);
long sys_open(const char* pathname, int flags, int mode);

long sys_fork();

long sys_exit(int exit_code);

// rusage is ignored.
struct rusage {};
long sys_wait4(pid_t pid, int* wstat, int options, struct rusage* rusage);

long sys_execve(const char* path, char* const argv[], char* const envp[]);

#endif