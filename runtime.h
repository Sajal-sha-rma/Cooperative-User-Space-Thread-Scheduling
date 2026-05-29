#pragma once

// Tiny cooperative user-space scheduler built on POSIX ucontext.
//
// One OS thread hosts many lightweight tasks. Tasks switch only at
// explicit yield() points — no preemption, no locks needed between
// yields. Stacks are heap-allocated and freed automatically when a
// task's entry function returns.

void   yield();
void   create_task(void (*func)());
void   run_scheduler();
