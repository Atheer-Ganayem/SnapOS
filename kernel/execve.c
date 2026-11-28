#include <sched.h>
#include <uaccess.h>
#include <mm.h>
#include <vfs.h>

long sys_execve(const char* path, char* const argv[], char* const envp[]) {
  (void)envp;
  struct task_struct* t = sched_current();

  // TODO: handle envp (not its ignored).
  if (!ACCESS_OK(path, PATH_MAX))
    return -EFAULT;

  char path_buf[PATH_MAX];
  long ret = strncpy_from_user(path_buf, path, PATH_MAX);
  if (ret < 0)
    return -EFAULT;
  else if (ret == PATH_MAX)
    return -ENAMETOOLONG;

  struct dentry* f = vfs_lookup(path);
  if (IS_ERR(f))
    return PTR_ERR(f);

  
}