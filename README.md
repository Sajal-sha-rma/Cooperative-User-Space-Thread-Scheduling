# User-Space Cooperative Scheduler

A minimal cooperative thread scheduler written from scratch in C++ on top
of POSIX `ucontext.h`. One OS thread hosts hundreds of lightweight
"tasks", each with its own stack and saved CPU context. Tasks switch
voluntarily by calling `yield()` — no preemption, no kernel involvement
on each switch, no locks required between yield points.

The included demo runs a bounded-buffer producer/consumer workload
(100 producers + 100 consumers exchanging 100,000 items through a
16-slot queue) and reports total runtime.

## Why this exists

A context switch in the kernel is expensive: it traps into kernel mode,
saves and restores the full register set, and often flushes microarch
state. A *user-space* context switch is just a function call that swaps
the stack pointer and a handful of callee-saved registers — orders of
magnitude cheaper. This project is a small, readable demonstration of
that idea.

## Build & run

Requires a POSIX system with `ucontext.h` (Linux, macOS, WSL). Tested
with `g++ 13` and `clang++ 16`.

```sh
make
make run
```

Or, without `make`:

```sh
g++ -std=c++17 -O2 -Wall -Wextra runtime.cpp main.cpp -o scheduler
./scheduler
```

Expected output:

```
Cooperative scheduler runtime: <microseconds> us
Produced=100000  Consumed=100000
```

## Files

| File | Role |
| --- | --- |
| [runtime.h](runtime.h)   | Public API: `create_task`, `yield`, `run_scheduler` |
| [runtime.cpp](runtime.cpp) | Scheduler, ready queue, task lifecycle (create / switch / free) |
| [main.cpp](main.cpp)     | Producer/consumer demo and timing harness |
| [Makefile](Makefile)     | Build, run, clean |

## How it works (in 60 seconds)

- Each task gets a heap-allocated stack (64 KB) and a `ucontext_t`
  holding its saved registers.
- A single FIFO `ready_queue` holds runnable tasks.
- `yield()` pushes the current task onto the queue and calls
  `swapcontext` to jump back to the scheduler.
- The scheduler pops the next task and `swapcontext`s into it.
- When a task's entry function returns, control falls through
  `uc_link` back to the scheduler, which detects the completion via a
  `task_yielded` flag and frees the task's stack and context.

## Limitations / future work

- Single-threaded.
- Cooperative only, a task that never yields starves the rest.
