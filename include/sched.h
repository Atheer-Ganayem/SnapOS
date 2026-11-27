#ifndef SCHED_H
#define SCHED_H

#include <task.h>

extern struct task_struct* init_task;

void create_idle_task();

struct task_struct* sched_current();
struct task_struct* sched_next();
void sched_enqueue(struct task_struct* t);
void sched_dequeue(struct task_struct* t);

void schedule();

int timer_irq_init();

void set_current_state(int state);

int wake_up_task(struct task_struct* t);

#endif 