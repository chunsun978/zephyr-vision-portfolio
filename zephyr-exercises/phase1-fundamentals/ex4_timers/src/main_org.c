/*
 * Exercise 4: Timers and Work Queues
 *
 * Learning Objectives:
 * - Use k_timer for periodic callbacks
 * - Submit work to work queues for deferred processing
 * - Create custom work queues with dedicated threads
 * - Understand ISR/timer callback constraints (keep them FAST!)
 *
 * Parts:
 * A) Periodic timer that fires every 100ms, increments counter
 * B) Timer submits work to system work queue instead of processing directly
 * C) Custom work queue with lower priority for processing
 *
 * Success Criteria:
 * - Timer fires accurately every 100ms
 * - Work handler runs in different context than timer callback
 * - No blocking operations in timer callback
 * - System remains responsive
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/*============================================================================
 * PART A: PERIODIC TIMER
 *============================================================================*/

/* TODO: Declare a counter variable that the timer will increment */
static uint32_t timer_counter = 0;

/* TODO: Define timer callback function
 *
 * This function is called every time the timer expires (100ms).
 * In Part A, it should simply increment the counter.
 *
 * IMPORTANT: Timer callbacks run in interrupt context!
 * - Keep them FAST (< 10 microseconds ideal)
 * - No blocking calls (k_sleep, k_mutex_lock with wait, etc.)
 * - No printk (it's slow!) - use atomic operations
 *
 * Hint: void my_timer_callback(struct k_timer *timer_id)
 */

/* TODO: Your timer callback here */
void timer_callback(struct k_timer *timer_id)
{
	/* TODO: Increment the counter
	 * Note: Since this is called from ISR context and only one timer
	 * accesses this variable, we don't need mutex protection here.
	 * In a real system with multiple ISRs, you'd use atomic operations.
	 */
	atomic_inc(&timer_counter);
}


/* TODO: Define the timer
 * Hint: K_TIMER_DEFINE(timer_name, expiry_fn, stop_fn)
 * - expiry_fn: Called when timer expires
 * - stop_fn: Called when timer is stopped (can be NULL)
 */
K_TIMER_DEFINE(my_periodic_timer, timer_callback, NULL);


/*============================================================================
 * PART B: WORK QUEUE (System Work Queue)
 *============================================================================*/

/* TODO: Declare variables for work queue example
 * - Counter for processed items
 * - Work structure
 * - Data to pass to work handler
 */
static uint32_t work_processed_count = 0;

/* TODO: Define work handler function
 *
 * This function is called by the work queue thread (NOT ISR context).
 * It can do longer processing, use blocking calls, etc.
 *
 * Measure how long this takes compared to timer callback!
 *
 * Hint: void my_work_handler(struct k_work *work)
 */
void work_handler(struct k_work *work)
{
	/* TODO:
	 * 1. Increment processed counter
	 * 2. Do some "processing" (simulate work with k_busy_wait or calculation)
	 * 3. Optionally print status (not too often - every 10th item?)
	 *
	 * Example "fake work":
	 * k_busy_wait(50);  // Simulate 50 microseconds of work
	 */
	work_processed_count++;

	/* Simulate some processing time */
	/* TODO: Add k_busy_wait(50) or similar */
	k_busy_wait(50);

	/* Print occasionally (not every time - too slow!) */
	if (work_processed_count % 10 == 0) {
		printk("Work processed: %u items\n", work_processed_count);
	}
}

/* TODO: Define the work structure
 * Hint: K_WORK_DEFINE(work_name, handler_function)
 */
K_WORK_DEFINE(my_work, work_handler);


/* TODO: Modify timer callback for Part B
 * Instead of just incrementing counter, submit work to queue
 *
 * Hint: k_work_submit(&work_structure)
 */
void timer_callback_part_b(struct k_timer *timer_id)
{
	/* TODO: Submit work to system work queue
	 * This is FAST - just adds to queue and wakes worker thread
	 */
	atomic_inc(&work_processed_count);
	k_work_submit(&my_work);
}


/*============================================================================
 * PART C: CUSTOM WORK QUEUE
 *============================================================================*/

/* TODO: Define custom work queue with dedicated thread
 *
 * System work queue is fine for quick tasks, but for heavy processing
 * or to control priority, create a custom work queue.
 *
 * Steps:
 * 1. Define stack for work queue thread
 * 2. Define work queue structure
 * 3. Start work queue with desired priority
 *
 * Hints:
 * K_THREAD_STACK_DEFINE(stack_name, stack_size);
 * struct k_work_q my_work_q;
 * k_work_queue_start(&my_work_q, stack, stack_size, priority, NULL);
 */

/* TODO: Define stack for custom work queue (2048 bytes) */
K_THREAD_STACK_DEFINE(my_work_q_stack, 2048);

/* TODO: Define work queue structure */
struct k_work_q my_work_q;

/* TODO: Define work handler for custom queue (similar to Part B) */
static uint32_t custom_work_count = 0;

void custom_work_handler(struct k_work *work)
{
	/* TODO: Similar to Part B, but using custom queue
	 * Can do longer processing since it's in dedicated low-priority thread
	 */
	custom_work_count++;

	/* Longer simulated work */
	k_busy_wait(100);  // 100 microseconds

	if (custom_work_count % 5 == 0) {
		printk("Custom queue processed: %u items\n", custom_work_count);
	}
}

/* TODO: Define work structure for custom queue */
K_WORK_DEFINE(my_custom_work, custom_work_handler);

/* TODO: Timer callback for Part C - submit to custom queue */
// void timer_callback_part_c(struct k_timer *timer_id)
// {
// 	/* TODO: Submit to custom work queue instead of system queue
// 	 * Hint: k_work_submit_to_queue(&my_work_q, &my_custom_work);
// 	 */
// 	k_work_submit_to_queue(&my_work_q, &my_custom_work);
// }


/*============================================================================
 * MEASUREMENT AND PROFILING
 *============================================================================*/

/* TODO: Add cycle counting to measure performance
 *
 * Use k_cycle_get_32() to measure how long things take:
 * - Timer callback execution time
 * - Work handler execution time
 *
 * This helps understand why we use work queues!
 */

// void measure_timer_callback_time(void)
// {
// 	/* TODO: Measure timer callback
// 	 * uint32_t start = k_cycle_get_32();
// 	 * ... do work ...
// 	 * uint32_t end = k_cycle_get_32();
// 	 * uint32_t cycles = end - start;
// 	 */
// 	uint32_t start = k_cycle_get_32();
// 	timer_callback(NULL);
// 	uint32_t end = k_cycle_get_32();
// 	uint32_t cycles = k_cycle_get_32() - start;
// 	printk("Timer callback execution time: %u cycles\n", cycles);
// 	return cycles;
// }


/*============================================================================
 * MAIN FUNCTION
 *============================================================================*/

int main(void)
{
	printk("\n=== Exercise 4: Timers and Work Queues ===\n\n");

	/* ========== PART A: Basic Periodic Timer ========== */
	printk("--- Part A: Periodic Timer (100ms) ---\n");
	printk("Starting timer that fires every 100ms...\n");

	/* TODO: Start the timer
	 * Hint: k_timer_start(&timer, K_MSEC(delay), K_MSEC(period))
	 * - delay: Initial delay before first expiry
	 * - period: Interval between subsequent expiries
	 *
	 * Example: k_timer_start(&my_periodic_timer, K_MSEC(100), K_MSEC(100));
	 */

	// k_timer_start(&my_periodic_timer, K_MSEC(100), K_MSEC(100));

	// /* Let it run for 2 seconds, then check counter */
	// k_sleep(K_MSEC(2000));

	// printk("After 2 seconds: timer fired %u times (expected ~20)\n", timer_counter);

	// /* Stop timer for Part A */
	// k_timer_stop(&my_periodic_timer);
	// printk("\n");


	// /* ========== PART B: System Work Queue ========== */
	// printk("--- Part B: Timer + System Work Queue ---\n");
	// printk("Timer now submits work to system work queue...\n");

	// /* TODO:
	//  * 1. Redefine the timer to use timer_callback_part_b
	//  * 2. Or use k_timer_init() to change the callback
	//  * 3. Start the timer again
	//  * 4. Let it run and observe work being processed
	//  */

	// /* For simplicity, we'll create a new timer for Part B */
	// K_TIMER_DEFINE(timer_part_b, timer_callback_part_b, NULL);

	// k_timer_start(&timer_part_b, K_MSEC(100), K_MSEC(100));
	// k_sleep(K_MSEC(2000));

	// printk("Work queue processed: %u items\n", work_processed_count);
	// k_timer_stop(&timer_part_b);
	// printk("\n");


	// /* ========== PART C: Custom Work Queue ========== */
	// printk("--- Part C: Custom Work Queue ---\n");
	// printk("Creating custom work queue with LOW priority...\n");

	// /* TODO: Initialize and start custom work queue
	//  * Hint: k_work_queue_start(&my_work_q, my_work_q_stack,
	//  *                          K_THREAD_STACK_SIZEOF(my_work_q_stack),
	//  *                          priority, NULL);
	//  *
	//  * Use LOW priority (higher number = lower priority)
	//  * Priority 10 = high, Priority 5 = medium, Priority 1 = low
	//  */

	// k_work_queue_init(&my_work_q);
	// k_work_queue_start(&my_work_q, my_work_q_stack, K_THREAD_STACK_SIZEOF(my_work_q_stack), 5, NULL);

	// /* Start timer that submits to custom queue */
	// K_TIMER_DEFINE(timer_part_c, timer_callback_part_c, NULL);

	// k_timer_start(&timer_part_c, K_MSEC(100), K_MSEC(100));
	// k_sleep(K_MSEC(2000));

	// printk("Custom queue processed: %u items\n", custom_work_count);
	// k_timer_stop(&timer_part_c);
	// printk("\n");


	/* ========== SUMMARY ========== */
	printk("=== Summary ===\n");
	printk("Part A - Timer counter: %u\n", timer_counter);
	// printk("Part B - System work queue: %u items\n", work_processed_count);
	// printk("Part C - Custom work queue: %u items\n", custom_work_count);
	printk("\n");

	/* TODO: Add your observations here
	 * Questions to answer:
	 * 1. Why did we use work queues in Parts B and C?
	 * 2. What's the advantage of custom work queue over system queue?
	 * 3. When would you use delayed work (k_work_schedule)?
	 * 4. How would you handle work queue overflow?
	 */

	printk("Exercise 4 complete! Review the code and answer questions.\n");

	/* Keep running */
	while (1) {
		k_sleep(K_SECONDS(10));
		printk("Still alive... (counters: timer=%u, sys_wq=%u, custom_wq=%u)\n",
		       timer_counter, work_processed_count, custom_work_count);
	}

	return 0;
}


/*============================================================================
 * QUESTIONS TO ANSWER (Write your answers in comments)
 *============================================================================
 *
 * 1. Why should timer callbacks be fast?
 * ANSWER:
 *
 *
 * 2. What's the difference between system work queue and custom work queue?
 * ANSWER:
 *
 *
 * 3. When would you use delayed work (k_work_schedule)?
 * ANSWER:
 *
 *
 * 4. How could you measure the actual execution time of timer callback vs work handler?
 * ANSWER:
 *
 *
 * 5. What happens if work handler takes longer than timer period?
 * ANSWER:
 *
 *
 *============================================================================*/

