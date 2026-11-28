#include <syscall.h>
#include <sched.h>
#include <mm.h>
#include <spinlock.h>
#include <list.h>
#include <drivers/vga.h>

long sys_exit(int exit_code) {
  struct task_struct* t = sched_current();

  spin_lock(&t->lock);
  
  t->exit_code = exit_code;

  // reparent.
  struct task_struct *child, *n;
  list_for_each_entry_safe(child, n, &t->children, sibling) {
    list_del(&child->sibling);
    list_add_tail(&child->sibling, &init_task->children);
  }

  
  mm_put(t->mm);

  spin_unlock(&t->lock);
  
  vga_print("Task with PID ");
  vga_putchar('0' + t->pid);
  vga_print(" is exitting.\n");
  
  local_irq_disable();
  task_set_state(t, EXIT_ZOMNBIE);
  
  wake_up(&t->parent->child_zombie_wait);

  schedule();

  vga_print("THIS SHOUDN'T PRINT\n");

  return 0; // shouldn't return.
}