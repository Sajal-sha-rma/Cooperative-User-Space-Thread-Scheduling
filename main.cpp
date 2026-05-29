#include "runtime.h"

#include <chrono>
#include <iostream>
#include <queue>

using namespace std;

#define CAPACITY	16
#define N_PRODUCERS	100
#define N_CONSUMERS	100
#define TOTAL_ITEMS	100000

queue<int> buffer;
int items_left_to_produce	= TOTAL_ITEMS;
int active_producers		= N_PRODUCERS;
int produced_count		= 0;
int consumed_count		= 0;

static void producer() {
	while (items_left_to_produce > 0) {
		while ((int)buffer.size() == CAPACITY) yield();
		if (items_left_to_produce <= 0) break;
		buffer.push(++produced_count);
		items_left_to_produce--;
		yield();
	}
	active_producers--;
}

static void consumer() {
	while (true) {
		while (buffer.empty()) {
			if (active_producers == 0) return;
			yield();
		}
		buffer.pop();
		consumed_count++;
		yield();
	}
}

int main() {
	for (int i = 0; i < N_PRODUCERS; i++) create_task(producer);
	for (int i = 0; i < N_CONSUMERS; i++) create_task(consumer);

	auto t0 = chrono::steady_clock::now();
	run_scheduler();
	auto t1 = chrono::steady_clock::now();

	auto us = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
	cout << "Cooperative scheduler runtime: " << us << " us\n";
	cout << "Produced=" << produced_count
	     << "  Consumed=" << consumed_count << "\n";
	return 0;
}
