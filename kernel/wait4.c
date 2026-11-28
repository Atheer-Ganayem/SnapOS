#include <syscall.h>
#include <sched.h>
#include <uaccess.h>
#include <mm.h>

static struct task_struct* find_zombie(struct task_struct* t, uint32_t pid) {
  struct task_struct *cur;
  
  spin_lock(&t->lock);
  list_for_each_entry(cur, &t->children, sibling) {
    // TODO: think weather i should lock the child or not. probably not (i think i need read_once).
    if (cur->state == EXIT_ZOMNBIE && (cur->pid == pid || pid == (uint32_t)-1)) {
      list_del(&cur->sibling);
      spin_unlock(&t->lock);
      return cur;
    }
  }

  spin_unlock(&t->lock);
  return NULL;
}

long sys_wait4(uint32_t pid, int* wstat, int options, struct rusage* rusage) {
  (void)options, (void)rusage;
  if (wstat && !ACCESS_OK(wstat, sizeof(uint32_t))) {
    return -EFAULT;
  }

  struct task_struct* t =  sched_current();

  struct task_struct* zombie = NULL;

  struct wait_queue_entry wait; 
  init_waitqueue_entry(&wait, t);
  
  while (!zombie) {
    prepare_to_wait(&t->child_zombie_wait, &wait, TASK_INTERRUPTIBLE);
    
    zombie = find_zombie(t, pid);
    if (!zombie) {
      schedule();
    }
  }

  finish_wait(&t->child_zombie_wait, &wait);

  if (wstat && copy_to_user(wstat, &zombie->exit_code, sizeof(uint32_t))) {
    return -EFAULT;
  }

  return zombie->pid;
}