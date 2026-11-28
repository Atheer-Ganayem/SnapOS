#include <syscall.h>
#include <sched.h>
#include <uaccess.h>
#include <mm.h>

static struct task_struct* find_zombie(struct task_struct* t, pid_t pid) {
  struct task_struct *cur;
  
  spin_lock(&t->lock);
  list_for_each_entry(cur, &t->children, sibling) {
    // TODO: think weather i should lock the child or not. probably not (i think i need read_once).
    if (cur->state == EXIT_ZOMNBIE && (cur->pid == pid || pid == (pid_t)-1)) {
      list_del(&cur->sibling);
      spin_unlock(&t->lock);
      return cur;
    }
  }

  spin_unlock(&t->lock);
  return NULL;
}

#include <drivers/vga.h>
long sys_wait4(pid_t pid, int* wstat, int options, struct rusage* rusage) {
  (void)options, (void)rusage;
  if (wstat && !ACCESS_OK(wstat, sizeof(pid_t))) {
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
      vga_print("going to sleep\n");
      schedule();
    }
  }

  finish_wait(&t->child_zombie_wait, &wait);

  if (wstat && copy_to_user(wstat, &zombie->exit_code, sizeof(pid_t))) {
    return -EFAULT;
  }

  return zombie->pid;
}