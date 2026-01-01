#include <zephyr/kernel.h>

// Define thread stacks
K_THREAD_STACK_DEFINE(thread_1_stack, 1024);
K_THREAD_STACK_DEFINE(thread_2_stack, 1024);

// Define thread data structures
static struct k_thread thread_1_data;
static struct k_thread thread_2_data;


void thread_1_entry(void *p1, void *p2, void *p3)
{
    while (1)
    {
        printk("Thread 1\n");
        k_sleep(K_SECONDS(1));
    }
}

void thread_2_entry(void *p1, void *p2, void *p3)
{
    while (1)
    {
        printk("Thread 2\n");
        k_sleep(K_SECONDS(1));
    }
}

int main(void)
{
    printk("Starting threads\n");

    k_thread_create(&thread_1_data, thread_1_stack, sizeof(thread_1_stack), 
                    thread_1_entry, NULL, NULL, NULL,
                    K_PRIO_COOP(10), 
                    0, K_NO_WAIT);

    k_thread_create(&thread_2_data, thread_2_stack, sizeof(thread_2_stack), 
                    thread_2_entry, NULL, NULL, NULL,
                    K_PRIO_COOP(10), 
                    0, K_NO_WAIT);

    k_thread_name_set(&thread_1_data, "Thread 1");
    k_thread_name_set(&thread_2_data, "Thread 2");

    while (1)
    {
        printk("Main thread\n");
        k_sleep(K_SECONDS(1));
    }
    
    return 0;
}