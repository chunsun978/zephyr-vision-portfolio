/*
 * Exercise 4: Timers and Work Queues
 *
 * - System remains responsive
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/atomic.h>

/*============================================================================
 * PART A: PERIODIC TIMER
 *============================================================================*/

/* TODO: Declare a counter variable that the timer will increment */
static uint32_t timer_counter = 0;

void timer_callback(struct k_timer *timer_id)
 {
	timer_counter++;
}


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

//K_TIMER_DEFINE(timer_part_b, timer_callback_part_b, NULL);
K_WORK_DEFINE(my_work, work_handler);


void timer_callback_part_b(struct k_timer *timer_id)
{
	k_work_submit(&my_work);
}

K_TIMER_DEFINE(timer_part_b, timer_callback_part_b, NULL);

/*============================================================================
 * PART C: CUSTOM WORK QUEUE
 *============================================================================*/

K_THREAD_STACK_DEFINE(my_work_q_stack, 2048);
struct k_work_q my_work_q;

static uint32_t custom_work_count = 0;

void custom_work_handler(struct k_work *work)
{
	custom_work_count++;

	k_busy_wait(100);  // 100 microseconds

	if (custom_work_count % 5 == 0) {
		printk("Custom queue processed: %u items\n", custom_work_count);
	}
}

K_WORK_DEFINE(my_custom_work, custom_work_handler);

void timer_callback_part_c(struct k_timer *timer_id)
{
	k_work_submit_to_queue(&my_work_q, &my_custom_work);
}


K_TIMER_DEFINE(timer_part_c, timer_callback_part_c, NULL);

/*============================================================================
 * MEASUREMENT AND PROFILING
 *============================================================================*/

void measure_timer_callback_time(void)
{
	uint32_t start = k_cycle_get_32();
	timer_callback(NULL);
	uint32_t end = k_cycle_get_32();
	uint32_t cycles = k_cycle_get_32() - start;
	printk("Timer callback execution time: %u cycles\n", cycles);
	return cycles;
}


/*============================================================================
 * MAIN FUNCTION
 *============================================================================*/

int main(void)
{
	printk("\n=== Exercise 4: Timers and Work Queues ===\n\n");

	/* ========== PART A: Basic Periodic Timer ========== */
	printk("--- Part A: Periodic Timer (100ms) ---\n");
	printk("Starting timer that fires every 100ms...\n");

	printk("Part A: Timer counter: %u\n", timer_counter);

	k_timer_start(&my_periodic_timer, K_MSEC(100), K_MSEC(100));

	/* Let it run for 2 seconds, then check counter */
	k_sleep(K_MSEC(2000));

	printk("After 2 seconds: timer fired %u times (expected ~20)\n", timer_counter);

	/* Stop timer for Part A */
	k_timer_stop(&my_periodic_timer);
	printk("\n");


	// /* ========== PART B: System Work Queue ========== */
	printk("--- Part B: Timer + System Work Queue ---\n");
	printk("Timer now submits work to system work queue...\n");

	/* Timer defined at global scope - just start it */
	k_timer_start(&timer_part_b, K_MSEC(100), K_MSEC(100));
	k_sleep(K_MSEC(2000));

	printk("Work queue processed: %u items\n", work_processed_count);
	k_timer_stop(&timer_part_b);
	printk("\n");


	// /* ========== PART C: Custom Work Queue ========== */
	printk("--- Part C: Custom Work Queue ---\n");
	printk("Creating custom work queue with LOW priority...\n");

	k_work_queue_init(&my_work_q);
	k_work_queue_start(&my_work_q, my_work_q_stack, K_THREAD_STACK_SIZEOF(my_work_q_stack), 5, NULL);

	K_TIMER_DEFINE(timer_part_c, timer_callback_part_c, NULL);

	k_timer_start(&timer_part_c, K_MSEC(100), K_MSEC(100));
	k_sleep(K_MSEC(2000));

	printk("Custom queue processed: %u items\n", custom_work_count);
	k_timer_stop(&timer_part_c);
	printk("\n");

	/* ========== SUMMARY ========== */
	printk("=== Summary ===\n");
	printk("Part A - Timer counter: %u\n", timer_counter);
	// printk("Part B - System work queue: %u items\n", work_processed_count);
	// printk("Part C - Custom work queue: %u items\n", custom_work_count);
	printk("\n");



	printk("Exercise 4 complete! Review the code and answer questions.\n");

	/* Keep running */
	while (1) {
		k_sleep(K_SECONDS(10));
		// printk("Still alive... (counters: timer=%u, sys_wq=%u, custom_wq=%u)\n",
		//        timer_counter, work_processed_count, custom_work_count);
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

