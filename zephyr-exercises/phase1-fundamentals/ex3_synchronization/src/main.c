#include <zephyr/kernel.h>

/*
 * Exercise 3: Synchronization Primitives
 * 
 * This exercise demonstrates:
 * - Part A: Mutex (protect shared resources from race conditions)
 * - Part B: Semaphore (producer-consumer synchronization)
 * - Part C: Message Queue (multi-producer single-consumer communication)
 * 
 * YOUR TASK: Implement all three parts below
 */

// ============================================================================
// PART A: MUTEX - Protecting Shared Counter
// ============================================================================

/*
 * TODO: Define global shared counter variable
 * TODO: Define and initialize mutex
 * TODO: Create 2 threads that increment counter 1000 times each
 * TODO: Test WITHOUT mutex first (observe race condition)
 * TODO: Test WITH mutex (correct behavior)
 * 
 * Expected result WITHOUT mutex: counter != 2000 (race condition!)
 * Expected result WITH mutex: counter == 2000 (correct!)
 * 
 * APIs to use:
 * - K_MUTEX_DEFINE(name) - define mutex
 * - k_mutex_lock(&mutex, K_FOREVER) - acquire lock
 * - k_mutex_unlock(&mutex) - release lock
 */

// Your code here for Part A

static int counter = 0;
//static struct k_mutex mutex;
K_MUTEX_DEFINE(mutex);

K_THREAD_STACK_DEFINE(thread_1_stack, 1024);
K_THREAD_STACK_DEFINE(thread_2_stack, 1024);
K_THREAD_STACK_DEFINE(thread_3_stack, 1024);
K_THREAD_STACK_DEFINE(thread_4_stack, 1024);
static struct k_thread thread_1_data;
static struct k_thread thread_2_data;
static struct k_thread thread_3_data;
static struct k_thread thread_4_data;
// only 1 count
 K_SEM_DEFINE(test_semaphore, 0, 1);

void thread_1_entry(void *p1, void *p2, void *p3)
{
    int thread_1_counter = 0;
    while (1) {
        k_mutex_lock(&mutex, K_FOREVER);
        counter++;
        k_mutex_unlock(&mutex);

        printk("Mutex:Thread 1 counter: %d\n", counter);
        k_sleep(K_SECONDS(2));
        thread_1_counter++;

        if (thread_1_counter >= 10) {
           break; 
        }
    }
}

void thread_2_entry(void *p1, void *p2, void *p3)
{
    int thread_2_counter = 0;
    //static int thread_2_counter = 0;
    while (1) {
        k_mutex_lock(&mutex, K_FOREVER);
        counter++;
        k_mutex_unlock(&mutex);

        printk("Mutex: Thread 2 counter: %d\n", counter);
        k_sleep(K_SECONDS(1));
        thread_2_counter++;

        if (thread_2_counter >= 10) {
           break; 
        }
    }
}

// this is a producer thread
void thread_3_entry(void *p1, void *p2, void *p3)   
{
    int thread_3_counter = 0;
    while (1) {
        counter++;
        printk("Semaphore: Thread producer counter: %d\n", counter);
        k_sem_give(&test_semaphore);
        k_sleep(K_SECONDS(1));

        thread_3_counter++;
        if (thread_3_counter >= 10) {
           break; 
        }
    }
}

void thread_4_entry(void *p1, void *p2, void *p3)
{
    int thread_4_counter = 0;
    while (1) {
        k_sem_take(&test_semaphore, K_FOREVER);
        printk("Semaphore: Thread comsumer counter: %d\n", counter);

        thread_4_counter++;

        if (thread_4_counter >= 10) {
           break; 
        }
    }
}

// ============================================================================
// PART B: SEMAPHORE - Producer/Consumer Pattern
// ============================================================================

/*
 * TODO: Define binary semaphore (initial count = 0)
 * TODO: Create producer thread that generates data every 500ms
 * TODO: Create consumer thread that waits for semaphore, then processes data
 * TODO: Producer signals semaphore after generating data
 * 
 * Expected result: Consumer processes every item, never misses data
 * 
 * APIs to use:
 * - K_SEM_DEFINE(name, initial_count, max_count) - define semaphore
 * - k_sem_give(&sem) - signal/increment semaphore
 * - k_sem_take(&sem, K_FOREVER) - wait/decrement semaphore
 */

// Your code here for Part B


// ============================================================================
// PART C: MESSAGE QUEUE - Multi-Producer Communication
// ============================================================================

/*
 * TODO: Define message structure (e.g., producer_id + data)
 * TODO: Define message queue with space for 10 messages
 * TODO: Create 3 producer threads sending messages
 * TODO: Create 1 consumer thread receiving and printing messages
 * 
 * Expected result: All messages received, no data loss
 * 
 * APIs to use:
 * - K_MSGQ_DEFINE(name, msg_size, max_msgs, align) - define message queue
 * - k_msgq_put(&msgq, &data, timeout) - send message
 * - k_msgq_get(&msgq, &data, timeout) - receive message
 */

// Your code here for Part C


// ============================================================================
// MAIN FUNCTION
// ============================================================================

int main(void)
{
    printk("=== Zephyr Synchronization Exercise ===\n\n");

    printk("--- Part A: Mutex Test ---\n");
    counter = 0;
    k_mutex_init(&mutex);
    k_thread_create(&thread_1_data, thread_1_stack, sizeof(thread_1_stack), 
                    thread_1_entry, NULL, NULL, NULL,
                    K_PRIO_COOP(10), 0, K_NO_WAIT);
    k_thread_create(&thread_2_data, thread_2_stack, sizeof(thread_2_stack), 
                    thread_2_entry, NULL, NULL, NULL,
                    K_PRIO_COOP(10), 0, K_NO_WAIT);
    k_thread_name_set(&thread_1_data, "Thread 1");
    k_thread_name_set(&thread_2_data, "Thread 2");

    // TODO: Start Part A - Mutex test
    // Your code here

    
    k_sleep(K_SECONDS(15));  // Let Part A complete
    
    // TODO: Start Part B - Semaphore test
    printk("\n--- Part B: Semaphore Test ---\n");
    // Your code here
    counter = 0;
    k_sem_init(&test_semaphore, 0, 1);
    k_thread_create(&thread_3_data, thread_3_stack, sizeof(thread_3_stack), 
                    thread_3_entry, NULL, NULL, NULL,
                    K_PRIO_COOP(10), 0, K_NO_WAIT);
    k_thread_create(&thread_4_data, thread_4_stack, sizeof(thread_4_stack), 
                    thread_4_entry, NULL, NULL, NULL,
                    K_PRIO_COOP(10), 0, K_NO_WAIT);
    k_thread_name_set(&thread_3_data, "Thread 3");
    k_thread_name_set(&thread_4_data, "Thread 4");

    
    k_sleep(K_SECONDS(15));  // Let Part B run
    
    // TODO: Start Part C - Message Queue test
    printk("\n--- Part C: Message Queue Test ---\n");
    // Your code here
    
    // Keep main running
    while (1) {
        printk("Main thread\n");
        k_sleep(K_SECONDS(10));
    }
    
    return 0;
}

