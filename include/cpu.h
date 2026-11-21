#ifndef CPU_H
#define CPU_H

struct cpu_local_data {
  void* kernel_stack;
  void* user_stack_scratch;
  struct task_struct* current;
};

extern struct cpu_local_data cpu0_data;

#endif