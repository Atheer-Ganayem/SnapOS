#include <sched.h>
#include <types.h>

long sys_fork() {
  struct task_struct* parent = sched_current();
  struct task_struct* child = task_birth(parent);
  if (IS_ERR(child))
    return PTR_ERR(child);

  arch_copy_context(child, parent);

  sched_enqueue(child);

  return child->pid;
}