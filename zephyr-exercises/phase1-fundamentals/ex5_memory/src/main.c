/*
 * Exercise 5: Memory Management (Modern Zephyr 3.0+ API)
 *
 * Learning Objectives:
 * - Understand different memory allocation strategies
 * - Use memory slabs for fixed-size allocation (FASTEST, real-time safe!)
 * - Use memory blocks for multiple fixed sizes (replaces old pools)
 * - Use heap (k_malloc/k_free) for flexible allocation
 * - Detect memory leaks
 * - Choose the right strategy for your use case
 *
 * Parts:
 * A) Memory slabs - fixed size blocks (⭐ START HERE!)
 * B) Memory blocks - multiple fixed sizes (replaces deprecated pools)
 * C) Heap allocation - standard malloc/free
 * D) Performance comparison
 * E) Multi-threaded test
 *
 * IMPORTANT: Memory Pools (k_mem_pool) were REMOVED in Zephyr 3.0+!
 * Use slabs or blocks instead.
 *
 * Success Criteria:
 * - Slab: Fast, predictable allocation (~20 cycles)
 * - Blocks: Multiple sizes, good performance (~51 cycles)
 * - Heap: No leaks after 1000 alloc/free cycles
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/mem_blocks.h>
#include <string.h>

/*============================================================================
 * PART A: MEMORY SLABS (⭐ BEST FOR REAL-TIME!)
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
 * - Allocate and free 100 times - measure speed
 * - Allocate all 8 blocks
 * - Try to allocate 9th - should fail
 * - Free and reallocate
 */

 K_MEM_SLAB_DEFINE(my_slab, 256, 8, 4);
void test_memory_slab(void)
{
	printk("\n=== Part A: Memory Slabs (⭐ Best for Real-Time!) ===\n");

	/* TODO: Your implementation here
	 *
	 * Hints:
	 * void *block;
	 * int ret = k_mem_slab_alloc(&my_slab, &block, K_NO_WAIT);
	 * if (ret == 0) {
	 *     // Success! block points to 256-byte buffer
	 *     // Use the memory...
	 *     memset(block, 0xAA, 256);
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
	 * printk("Slab allocation: %u cycles\n", cycles);
	 */

	void *block;
	int i;
	int ret;
	uint32_t total_cycles = 0;
	uint32_t start;
	uint32_t end;
	uint32_t cycles;
	int success_count = 0;


	// printk("TODO: Implement memory slab test\n");
	// printk("1. Allocate and free 100 times - measure speed\n");
	// printk("2. Allocate all 8 blocks\n");
	// printk("3. Try 9th allocation (should fail)\n");
	// printk("4. Free all and verify\n");
	// printk("\n⭐ Slabs are FASTEST - perfect for vision framebuffers!\n");

	printk("\n--- Test 1: Allocating 100 blocks\n");

	for (i = 0; i < 100; i++) {
		start = k_cycle_get_32();
		ret = k_mem_slab_alloc(&my_slab, &block, K_NO_WAIT);
		if (ret == 0) {
			memset(block, 0xAA, 256);
			k_mem_slab_free(&my_slab, block);
			success_count++;
		}

		end = k_cycle_get_32();
		cycles = end - start;
		total_cycles += cycles;
	}

	printk("Completed: %d, Success: %d, Total cycles: %u\n", i, success_count, total_cycles);
	printk("Average cycles per allocation: %u\n", total_cycles / 100);
	printk("Average cycles per success: %u\n", total_cycles / success_count);

	printk("\n\n");
	// Test 2: Allocate all 8 blocks
	printk("\n--- Test 2: Allocating all 8 blocks\n");
	success_count = 0;
	void *blocks[8];
	for (i = 0; i < 8; i++) {
		ret = k_mem_slab_alloc(&my_slab, &blocks[i], K_NO_WAIT);
		if (ret == 0) {
			success_count++;
		} else {
			printk("Block %d allocation failed\n", i);
			blocks[i] = NULL;
		}
	}
	printk("Completed: %d, Success: %d, Total cycles: %u\n", i, success_count, total_cycles);

	printk("\n\n");
	// Test 3: Try to allocate 9th block (should fail)
	printk("\n--- Test 3: Trying to allocate 9th block (should fail)\n");
	void *extra_block;
	ret = k_mem_slab_alloc(&my_slab, &extra_block, K_NO_WAIT);
	if (ret != 0) {
		printk("Extra 9 Success: Allocation failed as expected\n");
	} else {
		printk("Extra 9 Failure: Allocation succeeded unexpectedly\n");
	}
	printk("Extra 9 block: %p\n", extra_block);
	for (int j = 0; j < 8; j++) {
		printk("Block %d: %p\n", j, blocks[j]);
		k_mem_slab_free(&my_slab, blocks[j]);
	}

	if (extra_block != NULL) {
		printk("Freeing all blocks\n");
		printk("\n\n");
		k_mem_slab_free(&my_slab, extra_block);
	}

}

/*============================================================================
 * PART B: MEMORY BLOCKS (Replaces deprecated memory pools!)
 *============================================================================*/

/* TODO: Define memory blocks
 *
 * Memory blocks allow multiple fixed-size groups - like having multiple slabs.
 * This is the modern replacement for deprecated k_mem_pool!
 *
 * Good for: Different size buffers (messages, packets, data chunks)
 *
 * Syntax: SYS_MEM_BLOCKS_DEFINE(name, block_size, num_blocks, align)
 *
 * Example: 10 blocks of 64 bytes each
 * SYS_MEM_BLOCKS_DEFINE(small_blocks, 64, 10, 4);
 *
 * For this exercise, create THREE block groups:
 * - Small: 64 bytes × 10 blocks (for messages)
 * - Medium: 256 bytes × 5 blocks (for packets)
 * - Large: 1024 bytes × 3 blocks (for data chunks)
 */

/* TODO: Define your memory block groups here */

SYS_MEM_BLOCKS_DEFINE(small_blocks, 64, 10, 4);
SYS_MEM_BLOCKS_DEFINE(medium_blocks, 256, 5, 4);
SYS_MEM_BLOCKS_DEFINE(large_blocks, 1024, 3, 4);
/* TODO: Function to test memory blocks allocation
 *
 * Steps:
 * 1. Allocate from different size groups
 * 2. Use the memory (write test data)
 * 3. Free the blocks
 * 4. Measure allocation time
 * 5. Test allocation failures
 *
 * This demonstrates how blocks replace old memory pools!
 */

void test_memory_blocks(void)
{
	int ret;
	uint32_t total_cycles = 0;
	uint32_t start;
	uint32_t end;
	uint32_t cycles;
	int success_count = 0;
	int i;
	void *small_ptrs[10];
	void *medium_ptrs[5];
	void *large_ptrs[3];
	printk("\n=== Part B: Memory Blocks (Replaces old pools!) ===\n");

	printk("\n--- Test 1: Allocating from small_blocks (64B)\n");
	start = k_cycle_get_32();
	for (i = 0; i < 10; i++) {
		ret = sys_mem_blocks_alloc(&small_blocks, 1, &small_ptrs[i]);
		if (ret == 0) {
			success_count++;
		}
	}
	end = k_cycle_get_32();
	cycles = end - start;
	total_cycles += cycles;
	printk("Completed: %d, Success: %d, Total cycles: %u, Average cycles: %u\n", i, success_count, total_cycles, total_cycles / 10);

	printk("\n--- Test 2: Allocating from medium_blocks (256B)\n");
	start = k_cycle_get_32();
	for (i = 0; i < 5; i++) {
		ret = sys_mem_blocks_alloc(&medium_blocks, 1, &medium_ptrs[i]);
		if (ret == 0) {
			success_count++;
		}
	}
	end = k_cycle_get_32();
	cycles = end - start;
	total_cycles += cycles;
	printk("Average cycles per allocation: %u\n", total_cycles / 5);
	printk("Completed: %d, Success: %d, Total cycles: %u\n", i, success_count, total_cycles);

	printk("\n--- Test 3: Allocating from large_blocks (1KB)\n");
	start = k_cycle_get_32();
	for (i = 0; i < 3; i++) {
		ret = sys_mem_blocks_alloc(&large_blocks, 1, &large_ptrs[i]);
		if (ret == 0) {
			success_count++;
		}
	}
	end = k_cycle_get_32();
	cycles = end - start;
	total_cycles += cycles;
	printk("Average cycles per allocation: %u\n", total_cycles / 3);
	printk("Completed: %d, Success: %d, Total cycles: %u\n", i, success_count, total_cycles);


	// free all blocks
	sys_mem_blocks_free(&small_blocks, 10, small_ptrs);
	sys_mem_blocks_free(&medium_blocks, 5, medium_ptrs);
	sys_mem_blocks_free(&large_blocks, 3, large_ptrs);
	printk("Freeing all blocks\n");
	printk("\n\n");
}


/*============================================================================
 * PART C: HEAP ALLOCATION (k_malloc / k_free)
 *============================================================================*/

/* TODO: Function to test heap allocation
 *
 * Heap is flexible but:
 * - Slower than slabs/blocks (~520 cycles vs ~20 cycles!)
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
	 *     memset(ptr, 0xCC, size);
	 *     k_free(ptr);
	 * } else {
	 *     // Out of memory!
	 * }
	 *
	 * To detect leaks:
	 * - Note: We can't easily query heap free space in code
	 * - But we can track allocations vs frees
	 * - Run 1000 alloc/free cycles
	 * - Use shell command "kernel heap" before/after
	 */

	printk("TODO: Implement heap allocation test\n");
	printk("1. Allocate various sizes (32, 64, 128, 256 bytes)\n");
	printk("2. Free in different order than allocated\n");
	printk("3. Run 1000 alloc/free cycles\n");
	printk("4. Verify no memory leaks\n");
	printk("\nUse shell command: kernel heap\n");
	printk("Check before and after - should be same!\n");
	printk("\n⚠️  Heap is SLOW and fragments - avoid in real-time code!\n");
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
 * Expected results (STM32H7 @ 280MHz):
 * - Slab: ~20 cycles alloc, ~15 cycles free ⭐ FASTEST
 * - Blocks: ~51 cycles alloc, ~41 cycles free
 * - Heap: ~520 cycles alloc (best case), ~5000 (worst) ❌ SLOWEST
 *
 * For real-time systems: ALWAYS prefer slab or blocks!
 */

void benchmark_memory_allocation(void)
{
	printk("\n=== Part D: Performance Comparison ===\n");

	/* TODO: Your implementation here
	 *
	 * For each method (slab, blocks, heap):
	 * 1. Measure time for single allocation
	 * 2. Measure time for 1000 alloc/free pairs
	 * 3. Calculate average time
	 * 4. Print results in table format
	 *
	 * Example table:
	 * Method  | Alloc (cycles) | Free (cycles) | Total (1000x)
	 * --------|----------------|---------------|---------------
	 * Slab    | 20             | 15            | 35,000  ⭐
	 * Blocks  | 51             | 41            | 92,000
	 * Heap    | 520            | 100           | 620,000
	 */

	printk("TODO: Implement performance benchmark\n");
	printk("Compare: Slab vs Blocks vs Heap\n");
	printk("Metrics: Allocation speed, Deallocation speed\n");
	printk("\n⭐ Slabs should be ~25× FASTER than heap!\n");
}


/*============================================================================
 * PART E: MULTI-THREADED ACCESS
 *============================================================================*/

/* TODO: Test memory allocation from multiple threads
 *
 * Real-world scenario: Multiple threads need buffers
 *
 * Create 3 threads that:
 * 1. Allocate memory (slab/blocks/heap)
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
	int thread_id = (int)(intptr_t)arg1;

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
	                (void *)(intptr_t)1, NULL, NULL,
	                5, 0, K_NO_WAIT);

	k_thread_create(&thread2_data, thread2_stack,
	                K_THREAD_STACK_SIZEOF(thread2_stack),
	                memory_user_thread,
	                (void *)(intptr_t)2, NULL, NULL,
	                5, 0, K_NO_WAIT);

	k_thread_create(&thread3_data, thread3_stack,
	                K_THREAD_STACK_SIZEOF(thread3_stack),
	                memory_user_thread,
	                (void *)(intptr_t)3, NULL, NULL,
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
	printk("║  (Modern Zephyr 3.0+ API)              ║\n");
	printk("╚════════════════════════════════════════╝\n");
	printk("\n");
	printk("⚠️  IMPORTANT: Memory Pools (k_mem_pool) were\n");
	printk("    REMOVED in Zephyr 3.0+!\n");
	printk("    Use slabs or blocks instead.\n");

	/* Run all tests */
	test_memory_slab();
	test_memory_blocks();
	// test_heap_allocation();
	// benchmark_memory_allocation();
	// test_multithreaded_allocation();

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
	printk("4. Read: docs/ZEPHYR_MEMORY_MANAGEMENT_GUIDE.md\n");
	printk("\n");
	printk("Key Takeaways:\n");
	printk("⭐ Slabs: BEST for real-time (framebuffers!)\n");
	printk("✅ Blocks: Good for multiple sizes\n");
	printk("⚠️  Heap: AVOID in real-time code!\n");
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
 * 1. When would you use memory blocks vs memory slab?
 * ANSWER:
 *
 *
 * 2. Which is fastest: slab, blocks, or heap? Why?
 * ANSWER:
 *
 *
 * 3. What is memory fragmentation and which method is most susceptible?
 * ANSWER:
 *
 *
 * 4. For a real-time vision system, which method would you use for framebuffers?
 *    Why is slab the BEST choice?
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
 * 7. What happened to memory pools (k_mem_pool)?
 *    When were they removed and what replaced them?
 * ANSWER:
 *
 *
 *============================================================================*/
