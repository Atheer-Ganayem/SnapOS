#ifndef ARCH_CONTEXT_H
#define ARCH_CONTEXT_H

#include <stdint.h>

struct interrupt_frame {
  uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
  uint64_t rbp, rdi, rsi, rdx, rcx, rbx, rax;

  uint64_t error_code;

  uint64_t rip;
  uint64_t cs;
  uint64_t rflags;
  uint64_t rsp;
  uint64_t ss;
} __attribute__((packed));

struct switch_frame {
  uint64_t r15;
  uint64_t r14;
  uint64_t r13;
  uint64_t r12;
  uint64_t rbp;
  uint64_t rbx;
  uint64_t rflags;
  uint64_t rip;
} __attribute__((packed));

struct task_context {
  uint64_t rsp;
};

struct task_struct;
struct mm_struct;

void arch_init_context(struct task_struct* t, void* entry_point);
void arch_init_kthread_context(struct task_struct* t, void (*fn)(void*), void* arg);
void arch_setup_user_regs(struct task_struct* t, void* entry_point, void* user_sp) ;
void arch_switch_to(struct task_struct* prev, struct task_struct* next);
void arch_activate_mm(struct mm_struct* mm);

void arch_update_init_task_context(struct task_struct* t, void* entry_point);

void arch_copy_context(struct task_struct* child, struct task_struct* parent);

#endif
