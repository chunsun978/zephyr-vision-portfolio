/*
 * Exercise 5: Memory Management
 *
 * Learning Objectives:
 * - Understand different memory allocation strategies
 * - Use memory pools for variable-size allocation
 * - Use memory slabs for fixed-size allocation
 * - Use heap (k_malloc/k_free)
 * - Detect memory leaks
 * - Choose the right strategy for your use case
 *
 * Parts:
 * A) Memory pools - variable size blocks from pool
 * B) Memory slabs - fixed size blocks (fast, deterministic)
 * C) Heap allocation - standard malloc/free
 *
 * Success Criteria:
 * - Pool: Handle allocation failures gracefully
 * - Slab: Fast, predictable allocation
 * - Heap: No leaks after 1000 alloc/free cycles
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <string.h>

/*============================================================================
 * PART A: MEMORY POOLS
 *============================================================================*/

/* TODO: Define a memory pool
 *
 * Memory pools allow variable-size allocations from pre-allocated blocks.
 * Good for: Buffers of different sizes, dynamic but bounded allocation
 *
 * Syntax: K_MEM_POOL_DEFINE(name, min_size, max_size, num_blocks, align)
 *
 * Example: 10 blocks of 64 bytes each
 * K_MEM_POOL_DEFINE(my_pool, 64, 64, 10, 4);
 *
 * For this exercise, create a pool with:
 * - Minimum size: 64 bytes
 * - Maximum size: 64 bytes (all same size for simplicity)
 * - Number of blocks: 10
 * - Alignment: 4 bytes
 */

/* TODO: Define your memory pool here */


/* TODO: Function to test memory pool allocation
 *
 * Steps:
 * 1. Allocate memory from pool using k_mem_pool_alloc()
 * 2. Check if allocation succeeded
 * 3. Use the memory (write some data)
 * 4. Free the memory using k_mem_pool_free()
 *
 * Test scenarios:
 * - Allocate all 10 blocks - should succeed
 * - Try to allocate 11th block - should fail (no blocks left)
 * - Free some blocks, try again - should succeed
 */

void test_memory_pool(void)
{
	printk("\n=== Part A: Memory Pools ===\n");

	/* TODO: Your implementation here
	 *
	 * Hints:
	 * struct k_mem_block block;
	 * int ret = k_mem_pool_alloc(&my_pool, &block, size, K_NO_WAIT);
	 * if (ret == 0) {
	 *     // Success! block.data points to allocated memory
	 *     // Use the memory...
	 *     k_mem_pool_free(&block);
	 * } else {
	 *     // Allocation failed
	 * }
	 */

	printk("TODO: Implement memory pool test\n");
	printk("1. Allocate 10 blocks (should succeed)\n");
	printk("2. Try to allocate 11th block (should fail)\n");
	printk("3. Free some blocks\n");
	printk("4. Allocate again (should succeed)\n");
}


/*============================================================================
 * PART B: MEMORY SLABS
 *============================================================================*/

/* TODO: Define a memory slab
 *
 * Memory slabs are FAST and DETERMINISTIC - perfect for real-time!
 * All blocks are same size, allocated/freed in O(1) time.
 *
 * Good for: Frame buffers, packet buffers, fixed-size structures
 *
 * Syntax: K_MEM_SLAB_DEFINE(name, block_size, num_blocks, align)
 *
 * Example: 8 blocks of 256 bytes each
 * K_MEM_SLAB_DEFINE(my_slab, 256, 8, 4);
 *
 * For this exercise, create a slab with:
 * - Block size: 256 bytes (like small image buffers)
 * - Number of blocks: 8
 * - Alignment: 4 bytes
 */

/* TODO: Define your memory slab here */


/* TODO: Function to test memory slab allocation
 *
 * Steps:
 * 1. Allocate memory from slab using k_mem_slab_alloc()
 * 2. Measure allocation time (should be FAST)
 * 3. Use the memory
 * 4. Free the memory using k_mem_slab_free()
 *
 * Test scenarios:
 * - Allocate and free 1000 times - measure speed
 * - Allocate all 8 blocks
 * - Try to allocate 9th - should fail
 * - Free and reallocate
 */

void test_memory_slab(void)
{
	printk("\n=== Part B: Memory Slabs ===\n");

	/* TODO: Your implementation here
	 *
	 * Hints:
	 * void *block;
	 * int ret = k_mem_slab_alloc(&my_slab, &block, K_NO_WAIT);
	 * if (ret == 0) {
	 *     // Success! block points to 256-byte buffer
	 *     // Use the memory...
	 *     k_mem_slab_free(&my_slab, block);
	 * } else {
	 *     // Allocation failed
	 * }
	 *
	 * Timing:
	 * uint32_t start = k_cycle_get_32();
	 * ... allocate ...
	 * uint32_t end = k_cycle_get_32();
	 * uint32_t cycles = end - start;
	 */

	printk("TODO: Implement memory slab test\n");
	printk("1. Allocate and free 100 times - measure speed\n");
	printk("2. Allocate all 8 blocks\n");
	printk("3. Try 9th allocation (should fail)\n");
	printk("4. Free all and verify\n");
}


/*============================================================================
 * PART C: HEAP ALLOCATION (k_malloc / k_free)
 *============================================================================*/

/* TODO: Function to test heap allocation
 *
 * Heap is flexible but:
 * - Slower than pools/slabs
 * - Can fragment
 * - Not deterministic (real-time systems beware!)
 *
 * Good for: Variable sizes, not time-critical, convenience
 *
 * Steps:
 * 1. Allocate memory using k_malloc()
 * 2. Check for NULL (allocation failed?)
 * 3. Use the memory
 * 4. Free using k_free()
 * 5. Run 1000 cycles - detect leaks!
 *
 * Test scenarios:
 * - Allocate various sizes (32, 64, 128, 256 bytes)
 * - Allocate and free in different orders
 * - Check for fragmentation
 * - Verify no memory leaks
 */

void test_heap_allocation(void)
{
	printk("\n=== Part C: Heap Allocation ===\n");

	/* TODO: Your implementation here
	 *
	 * Hints:
	 * void *ptr = k_malloc(size);
	 * if (ptr != NULL) {
	 *     // Success!
	 *     // Use the memory...
	 *     k_free(ptr);
	 * } else {
	 *     // Out of memory!
	 * }
	 *
	 * To detect leaks:
	 * - Note heap free space before: Use shell command "kernel heap"
	 * - Run 1000 alloc/free cycles
	 * - Check heap free space after
	 * - Should be the same!
	 */

	printk("TODO: Implement heap allocation test\n");
	printk("1. Allocate various sizes (32, 64, 128, 256 bytes)\n");
	printk("2. Free in different order than allocated\n");
	printk("3. Run 1000 alloc/free cycles\n");
	printk("4. Verify no memory leaks\n");
	printk("\nUse shell command: kernel heap\n");
}


/*============================================================================
 * PART D: COMPARISON AND BENCHMARKING
 *============================================================================*/

/* TODO: Compare performance of all three methods
 *
 * Measure for each method:
 * - Allocation time (cycles)
 * - Deallocation time (cycles)
 * - Total time for 1000 alloc/free pairs
 * - Success rate (how many allocations succeeded)
 *
 * Expected results:
 * - Slab: FASTEST (O(1), deterministic)
 * - Pool: Medium (more overhead than slab)
 * - Heap: SLOWEST (search for free block, fragmentation)
 *
 * For real-time systems: ALWAYS prefer slab or pool!
 */

void benchmark_memory_allocation(void)
{
	printk("\n=== Part D: Performance Comparison ===\n");

	/* TODO: Your implementation here
	 *
	 * For each method (pool, slab, heap):
	 * 1. Measure time for single allocation
	 * 2. Measure time for 1000 alloc/free pairs
	 * 3. Calculate average time
	 * 4. Print results in table format
	 *
	 * Example table:
	 * Method    | Alloc (cycles) | Free (cycles) | Total (1000x)
	 * ----------|----------------|---------------|---------------
	 * Pool      | 150            | 50            | 200,000
	 * Slab      | 25             | 20            | 45,000
	 * Heap      | 300            | 100           | 400,000
	 */

	printk("TODO: Implement performance benchmark\n");
	printk("Compare: Pool vs Slab vs Heap\n");
	printk("Metrics: Allocation speed, Deallocation speed\n");
}


/*============================================================================
 * PART E: MULTI-THREADED ACCESS
 *============================================================================*/

/* TODO: Test memory allocation from multiple threads
 *
 * Real-world scenario: Multiple threads need buffers
 *
 * Create 3 threads that:
 * 1. Allocate memory (pool/slab/heap)
 * 2. Do some work (simulate with k_sleep)
 * 3. Free the memory
 * 4. Repeat 10 times
 *
 * Verify:
 * - Thread-safe allocation (Zephyr handles this)
 * - No deadlocks
 * - No memory leaks
 * - Fair allocation (all threads get memory)
 */

/* Thread stacks */
#define THREAD_STACK_SIZE 1024
K_THREAD_STACK_DEFINE(thread1_stack, THREAD_STACK_SIZE);
K_THREAD_STACK_DEFINE(thread2_stack, THREAD_STACK_SIZE);
K_THREAD_STACK_DEFINE(thread3_stack, THREAD_STACK_SIZE);

struct k_thread thread1_data;
struct k_thread thread2_data;
struct k_thread thread3_data;

/* TODO: Thread function that allocates and frees memory */
void memory_user_thread(void *arg1, void *arg2, void *arg3)
{
	int thread_id = (int)arg1;

	printk("Thread %d started\n", thread_id);

	/* TODO:
	 * 1. Allocate memory from slab or heap
	 * 2. Simulate work: k_sleep(K_MSEC(100))
	 * 3. Free the memory
	 * 4. Repeat 10 times
	 * 5. Track: successful allocations, failures
	 */

	for (int i = 0; i < 10; i++) {
		// TODO: Allocate
		// TODO: Use memory (write thread ID into it?)
		// TODO: Sleep
		// TODO: Free

		k_sleep(K_MSEC(100));
	}

	printk("Thread %d completed\n", thread_id);
}

void test_multithreaded_allocation(void)
{
	printk("\n=== Part E: Multi-Threaded Access ===\n");

	/* TODO: Create 3 threads that all allocate memory concurrently
	 *
	 * k_thread_create(&thread_data, stack, stack_size,
	 *                 thread_func, arg1, arg2, arg3,
	 *                 priority, 0, K_NO_WAIT);
	 */

	printk("TODO: Create 3 threads that allocate memory\n");
	printk("Verify: Thread-safe, no deadlocks, no leaks\n");

	/* Create threads */
	k_thread_create(&thread1_data, thread1_stack,
	                K_THREAD_STACK_SIZEOF(thread1_stack),
	                memory_user_thread,
	                (void *)1, NULL, NULL,
	                5, 0, K_NO_WAIT);

	k_thread_create(&thread2_data, thread2_stack,
	                K_THREAD_STACK_SIZEOF(thread2_stack),
	                memory_user_thread,
	                (void *)2, NULL, NULL,
	                5, 0, K_NO_WAIT);

	k_thread_create(&thread3_data, thread3_stack,
	                K_THREAD_STACK_SIZEOF(thread3_stack),
	                memory_user_thread,
	                (void *)3, NULL, NULL,
	                5, 0, K_NO_WAIT);

	/* Wait for threads to complete */
	k_sleep(K_SECONDS(2));

	printk("Multi-threaded test complete\n");
}


/*============================================================================
 * MAIN FUNCTION
 *============================================================================*/

int main(void)
{
	printk("\n");
	printk("╔════════════════════════════════════════╗\n");
	printk("║  Exercise 5: Memory Management         ║\n");
	printk("╚════════════════════════════════════════╝\n");

	/* Run all tests */
	test_memory_pool();
	test_memory_slab();
	test_heap_allocation();
	benchmark_memory_allocation();
	test_multithreaded_allocation();

	/* Summary */
	printk("\n");
	printk("═══════════════════════════════════════\n");
	printk("         EXERCISE COMPLETE!            \n");
	printk("═══════════════════════════════════════\n");
	printk("\n");
	printk("Next steps:\n");
	printk("1. Answer the questions below (in comments)\n");
	printk("2. Try the shell commands:\n");
	printk("   - kernel heap\n");
	printk("   - kernel stacks\n");
	printk("3. Experiment with allocation failures\n");
	printk("\n");

	/* Keep running for shell access */
	while (1) {
		k_sleep(K_SECONDS(60));
	}

	return 0;
}


/*============================================================================
 * QUESTIONS TO ANSWER (Write your answers in comments)
 *============================================================================
 *
 * 1. When would you use a memory pool vs memory slab?
 * ANSWER:
 *
 *
 * 2. Which is fastest: pool, slab, or heap? Why?
 * ANSWER:
 *
 *
 * 3. What is memory fragmentation and which method is most susceptible?
 * ANSWER:
 *
 *
 * 4. For a real-time vision system, which method would you use for framebuffers?
 * ANSWER:
 *
 *
 * 5. How can you detect memory leaks in Zephyr?
 * ANSWER:
 *
 *
 * 6. What happens if you call k_malloc() in an ISR?
 * ANSWER:
 *
 *
 *============================================================================*/

