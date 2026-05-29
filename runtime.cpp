#include "runtime.h"

#include <ucontext.h>
#include <cstdlib>
#include <queue>

using namespace std;

#define STACK_SIZE (64 * 1024)

static ucontext_t  main_ctx;
static ucontext_t  scheduler_ctx;
static ucontext_t* current_task = nullptr;

static queue<ucontext_t*> ready_queue;

// Set to true inside yield() before swapping back to the scheduler.
// If still false when the scheduler regains control, the task fell
// through to uc_link (i.e. its entry function returned) and we can
// free its stack and context.
static bool task_yielded = false;

static void scheduler_loop() {
	while (!ready_queue.empty()) {
		current_task = ready_queue.front();
		ready_queue.pop();

		task_yielded = false;
		swapcontext(&scheduler_ctx, current_task);

		if (!task_yielded) {
			free(current_task->uc_stack.ss_sp);
			delete current_task;
		}
	}
}

void yield() {
	ready_queue.push(current_task);
	task_yielded = true;
	swapcontext(current_task, &scheduler_ctx);
}

void create_task(void (*func)()) {
	ucontext_t* ctx = new ucontext_t;
	getcontext(ctx);
	ctx->uc_stack.ss_sp   = malloc(STACK_SIZE);
	ctx->uc_stack.ss_size = STACK_SIZE;
	ctx->uc_link          = &scheduler_ctx;
	makecontext(ctx, func, 0);
	ready_queue.push(ctx);
}

void run_scheduler() {
	getcontext(&scheduler_ctx);
	scheduler_ctx.uc_stack.ss_sp   = malloc(STACK_SIZE);
	scheduler_ctx.uc_stack.ss_size = STACK_SIZE;
	scheduler_ctx.uc_link          = &main_ctx;
	makecontext(&scheduler_ctx, scheduler_loop, 0);

	swapcontext(&main_ctx, &scheduler_ctx);

	free(scheduler_ctx.uc_stack.ss_sp);
}
