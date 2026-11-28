#ifndef TASK_H
#define TASK_H

#include <stdint.h>
#include <asm/context.h>
#include <list.h>
#include <spinlock.h>
#include <wait.h>
#include <types.h>

#define TASK_RUNNING        0
#define TASK_INTERRUPTIBLE  1 // sleeping
#define TASK_INTERRUPTIBLE  1 // sleeping
#define EXIT_ZOMNBIE        0x20

#define TASK_KERNEL_STACK_PAGE_COUNT 4
#define TASK_KERNEL_STACK_SIZE (TASK_KERNEL_STACK_PAGE_COUNT * PAGE_SIZE)

#define TASK_USER_STACK_PAGE_COUNT 4
#define TASK_USER_STACK_SIZE (TASK_USER_STACK_PAGE_COUNT * PAGE_SIZE)
#define TASK_USER_STACK_TOP_ADDR  0x7FFFFFFFF000ULL


#define OPEN_FILE_TABLE_COUNT 16

struct file;
struct task_struct {
  pid_t pid;
  uint32_t state;
  
  struct task_struct* parent;
  struct list_head children;
  struct list_head sibling;

  int exit_code;

  struct wait_queue_head child_zombie_wait;

  void* kernel_stack;
  struct mm_struct* mm;
  struct task_context ctx;

  struct file* fd[OPEN_FILE_TABLE_COUNT];

  struct list_head run_node;

  spinlock_t lock;
};


struct task_struct* kthread_create(void (*fn)(void*), void* arg);
int kthread_run(void (*fn)(void*), void* arg);

void init_task_init(void* arg);

void __task_set_state(struct task_struct* t, int state);
void task_set_state(struct task_struct* t, int state);

struct file;
int task_insert_fd(struct task_struct* t, struct file* f);
struct file* task_get_file(struct task_struct* t, int fd);
struct file* task_current_get_file(int fd);

struct task_struct* task_birth(struct task_struct* parent);

#endif