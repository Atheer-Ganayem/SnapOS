#include <drivers/vga.h>
#include <mm.h>
#include <string.h>
#include <drivers/ahci.h>
#include <types.h>
#include <fs/ext2.h>
#include <sched.h>
#include <asm/irq.h>
#include <irq.h>
#include <cpu.h>
#include <tty.h>

void panic(char* s) {
  if (s) {
    vga_print_color(s, VGA_COLOR_RED);
  }

  while (1) {
    __asm__ volatile("cli; hlt");
  };
}

extern struct dentry* vfs_root;

struct cpu_local_data cpu0_data = {};

extern int ps2_kyb_init();

void kmain() {
  int res = early_pmm_init(); 
  if (res < 0) {
    panic(NULL);
  }
  
  res = vmm_init();
  if (res < 0) {
    panic(NULL);
  }

  vga_init();
  vga_print("vga_init ");


  res = pmm_init();
  if (res != 0) {
    panic("pmm_init() failed.");
  }

  vga_print("pmm_init ");

  setup_stage2();

  vga_print("stage2_init ");

  if (ahci_init() < 0)
    panic("failed to init ACHI.\n");

  vga_print("ahci_init ");


  vfs_init();
  if (vfs_scan_partitions() < 0)
    panic("partition_scan failed.\n");

  vga_print("vfs_init ");

  res = vfs_mount_root();
  if (res < 0)
    panic("couldn't mount root,\n");

  vga_print_color("\nmounted root! (", VGA_COLOR_GREEN);
  vga_print_color((char*)((struct ext2_fs_info*)vfs_root->sb->priv_data)->superblock.volume_name, VGA_COLOR_GREEN);
  vga_putchar_color('0' + ((struct ext2_inode_info*)vfs_root->inode->priv_data)->inode->hard_links_count, VGA_COLOR_RED);
  vga_print(")\n");


  if (ps2_kyb_init() != 0)
    panic("couldn't init kyb.\n");

  if (tty_init() < 0)
    panic("couldn'y init tty.\n");

  create_idle_task();

  res = kthread_run(init_task_init, "bin/init");
  if (res < 0) {
    panic("kthread run err\n");
  }
  
  if (timer_irq_init() != 0)
  panic("failed to init timer irq.\n");
  
  local_irq_enable();
  schedule();


  /*
    - protection against passing syscall number out of range.
    - Add READ/WRITE _ONCE in list.h and read more about ot.
    - just noticed we are using "hlt" which is arch specefic in kernel.c
    - Bug in kmalloc, check 'TODO' comment there.
    - 'TODO' comments in ahci.
    - TODO: TTY change fg function and wakeup (also the wakeup function should wakeup based on an id).
    - TODO: locks in sched.c
    - TODO: lower/higher addresses should be arch specific. Also ACCESS_OK.
    - TODO: schedule disable/enable irq without save/restore. Also do something like linux's schedule_tail().
    - TODO: cpu_local_data should be arch dependent
    - TOOD: mm_allocation is not the best. just do struct page and vma. also im not freeing on mm_put.
    - TODO: barriers (some are implemented incorrectly, and some not implemented at all). Also cpu_relax.
    - TOOD: Change interrupt frame struct name to better name like linux (pt_regs i think).
    - TODO: Change arch_update_init_task_context to arch_setup_user_regs (which takes rap,
      also changes interrupt frame registers including the registers that sysret use because
      this gonna be generic for init task and execv).
    - TODO: i need to add cwd to task_struct. also open and execve should handle relative paths.
  */

  while (1) {
    __asm__ volatile("hlt");
  }
}