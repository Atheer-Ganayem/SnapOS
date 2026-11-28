#include <task.h>
#include <types.h>
#include <sched.h>
#include <mm.h>


static uint32_t get_next_pid() {
  static uint32_t counter = 1;
  return counter++;
}

struct task_struct* task_alloc() {
  struct task_struct* t = kzalloc(sizeof(struct task_struct));
  if (!t)
    return ERR_PTR(-ENOMEM);

  t->kernel_stack = alloc_pages(TASK_KERNEL_STACK_PAGE_COUNT);
  if (!t->kernel_stack) {
    kfree(t);
    return ERR_PTR(-ENOMEM);
  }

  t->pid = get_next_pid();
  t->mm = NULL;

  INIT_LIST_HEAD(&t->run_node);
  INIT_LIST_HEAD(&t->children);
  INIT_LIST_HEAD(&t->sibling);
  init_waitqueue_head(&t->child_zombie_wait);
  spin_lock_init(&t->lock);

  return t;
}

struct task_struct* kthread_create(void (*fn)(void*), void* arg) {
  struct task_struct* t = task_alloc();
  if (IS_ERR(t))
    return t;

  t->mm = NULL;

  arch_init_kthread_context(t, fn, arg);

  return t;
}

int kthread_run(void (*fn)(void*), void* arg) {
  struct task_struct* t = kthread_create(fn, arg);
  if (IS_ERR(t))
    return PTR_ERR(t);

  sched_enqueue(t);

  return 0;
}

inline void __task_set_state(struct task_struct* t, int state) {
  t->state = state;
}

void task_set_state(struct task_struct* t, int state) {
  unsigned long flags;
  spin_lock_irqsave(t->lock, flags);
  __task_set_state(t, state);
  spin_unlock_irqrestore(&t->lock, flags);
}

int task_insert_fd(struct task_struct* t, struct file* f) {
  int ret = -1;

  unsigned long flags;
  spin_lock_irqsave(t->lock, flags);
  
  for (int i = 0; i < OPEN_FILE_TABLE_COUNT; i++) {
    if (!t->fd[i]) {
      t->fd[i] = f;
      ret = i;
      break;
    }
  }

  spin_unlock_irqrestore(&t->lock, flags);
  return ret;
}

struct file* task_get_file(struct task_struct* t, int fd) {
  unsigned long flags;
  spin_lock_irqsave(t->lock, flags);
  
  struct file* f = t->fd[fd];

  spin_unlock_irqrestore(&t->lock, flags);

  return f;
}

inline struct file* task_current_get_file(int fd) {
  return task_get_file(sched_current(), fd);
}

// I think the name is funny.
struct task_struct* task_birth(struct task_struct* parent) {
  struct task_struct* child = task_alloc();
  if (IS_ERR(child))
    return child;

  struct mm_struct* child_mm = mm_clone(parent->mm);
  if (IS_ERR(child_mm)) {
    // TODO: free the child task.
    return (struct task_struct*)child_mm;
  }

  child->parent = parent;
  child->mm = child_mm;
  list_add_tail(&child->sibling, &parent->children);

  // TODO: make it thread safe.
  for (int i = 0; i < OPEN_FILE_TABLE_COUNT; i++) {
    child->fd[i] = parent->fd[i];
  }

  return child;
}