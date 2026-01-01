# Phase 1: Zephyr Fundamentals - Fill the Gaps

**Goal**: Master the core Zephyr concepts you need before image processing

**Your Background**: You already know:
- ✅ Zephyr build system (west, CMakeLists.txt)
- ✅ Device tree basics
- ✅ Custom drivers (TMP117)
- ✅ LVGL graphics

**Missing Skills** (Focus Here):
- 🎯 Multi-threading and scheduling
- 🎯 Synchronization (mutexes, semaphores, message queues)
- 🎯 Timers and work queues
- 🎯 Memory management (pools, slabs, heap)

---

## 📚 Required Reading Before Starting

**Zephyr Documentation** (30-60 minutes):
1. https://docs.zephyrproject.org/latest/kernel/services/threads/index.html
2. https://docs.zephyrproject.org/latest/kernel/services/synchronization/index.html
3. https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html
4. https://docs.zephyrproject.org/latest/kernel/memory_management/index.html

**Don't just skim - understand the concepts!**

---

## 🎯 Exercise 2: Multi-Threading

**Location**: `ex2_threading/`

**Objective**: Create 3 threads with different priorities and understand scheduling

**Your Task** (Write all code yourself):
1. Create 3 threads using `k_thread_create()`
2. Each thread has different priority (HIGH, MED, LOW)
3. Each thread prints its name and priority every N seconds (different N for each)
4. Use `k_sleep()` with different intervals

**What You'll Learn**:
- Thread creation and stack allocation
- Priority-based preemptive scheduling
- How Zephyr scheduler works

**Success Criteria**:
- High priority thread runs whenever it's ready
- Medium priority only runs when high is sleeping
- Low priority only runs when both others are sleeping
- All threads print their messages in correct order

**Files You Need to Create**:
```
ex2_threading/
├── CMakeLists.txt
├── prj.conf
└── src/
    └── main.c
```

**Hints**:
- Use `K_THREAD_STACK_DEFINE()` for stack allocation
- Priority: Lower number = higher priority (0 = highest)
- Use `printk()` to see scheduling behavior
- Try different sleep times to see preemption

**Questions to Answer** (Write in comments):
- What happens if two threads have the same priority?
- What happens if you make all threads same priority?
- How does Zephyr decide which thread runs next?

---

## 🎯 Exercise 3: Synchronization

**Location**: `ex3_sync/`

**Objective**: Use mutexes, semaphores, and message queues

**Your Task**:

**Part A: Mutex** (Protect shared resource)
1. Create a shared counter variable
2. Create 2 threads that increment the counter 1000 times each
3. WITHOUT mutex first - observe race condition (wrong final value)
4. WITH mutex - fix the race condition (correct final value = 2000)

**Part B: Semaphore** (Producer-Consumer)
1. Create producer thread that generates random numbers
2. Create consumer thread that processes them
3. Use binary semaphore to signal data ready
4. Producer signals, consumer waits

**Part C: Message Queue** (Thread Communication)
1. Create 3 producer threads
2. Create 1 consumer thread
3. Producers send messages to queue
4. Consumer receives and prints messages

**What You'll Learn**:
- When to use mutex vs semaphore vs message queue
- Race conditions and how to prevent them
- Inter-thread communication patterns

**Success Criteria**:
- Mutex: Final counter = 2000 (no race condition)
- Semaphore: Consumer never misses data
- Message queue: All messages received in order

**Hints**:
- `k_mutex_init()`, `k_mutex_lock()`, `k_mutex_unlock()`
- `k_sem_init()`, `k_sem_give()`, `k_sem_take()`
- `K_MSGQ_DEFINE()`, `k_msgq_put()`, `k_msgq_get()`

**Questions to Answer**:
- What's the difference between mutex and binary semaphore?
- When would you use counting semaphore?
- What happens if message queue is full?

---

## 🎯 Exercise 4: Timers and Work Queues

**Location**: `ex4_timers/`

**Objective**: Use timers for periodic tasks and work queues for deferred processing

**Your Task**:

**Part A: Periodic Timer**
1. Create timer that fires every 100ms
2. Timer callback increments counter
3. Main thread prints counter every second

**Part B: Work Queue**
1. Timer submits work to queue instead of doing work directly
2. Work handler does the actual processing
3. Measure: Timer callback time vs work handler time

**Part C: Custom Work Queue**
1. Create custom work queue with dedicated thread
2. Submit work from timer
3. Work queue thread processes at lower priority

**What You'll Learn**:
- Keep ISR/timer callbacks FAST (submit work, don't process)
- Deferred work processing pattern
- System work queue vs custom work queue

**Success Criteria**:
- Timer fires accurately every 100ms
- Work handler runs in different context
- No blocking in timer callback
- System remains responsive

**Hints**:
- `k_timer_init()`, `k_timer_start()`
- `K_WORK_DEFINE()`, `k_work_submit()`
- `K_WORK_QUEUE_DEFINE()`
- Use `k_cycle_get_32()` to measure time

**Questions to Answer**:
- Why should timer callbacks be fast?
- What's the difference between system work queue and custom?
- When would you use delayed work?

---

## 🎯 Exercise 5: Memory Management

**Location**: `ex5_memory/`

**Objective**: Use different memory allocation strategies

**Your Task**:

**Part A: Memory Pools**
1. Create memory pool with 10 blocks of 64 bytes
2. Allocate/free blocks from multiple threads
3. Handle allocation failures gracefully

**Part B: Memory Slabs**
1. Create memory slab for fixed-size buffers (256 bytes)
2. Allocate, use, and free slabs
3. Compare with malloc/free

**Part C: Heap Allocation**
1. Use `k_malloc()` and `k_free()`
2. Track memory usage
3. Detect memory leaks

**What You'll Learn**:
- When to use pool vs slab vs heap
- Memory fragmentation
- Real-time allocation strategies

**Success Criteria**:
- Pool: Handle allocation failures correctly
- Slab: Fast, deterministic allocation
- Heap: No memory leaks after 1000 alloc/free cycles

**Hints**:
- `K_MEM_POOL_DEFINE()`, `k_mem_pool_alloc()`
- `K_MEM_SLAB_DEFINE()`, `k_mem_slab_alloc()`
- `k_malloc()`, `k_free()`
- Use shell commands to check heap: `kernel stacks`, `kernel heap`

**Questions to Answer**:
- Which is fastest: pool, slab, or heap?
- Which is most predictable (real-time)?
- When would you use each one?

---

## 🛠️ How to Work on Exercises

### Setup Environment
```bash
cd ~/projects/embedded-vision-processing
source zephyr-venv/bin/activate
export ZEPHYR_BASE=~/projects/embedded-vision-processing/zephyr-apps/zephyr
```

### Build and Flash (STM32H7B3I-DK)
```bash
cd zephyr-exercises/phase1-fundamentals/ex2_threading
west build -b stm32h7b3i_dk
west flash
```

### Monitor Output
```bash
# Serial console (adjust device if needed)
minicom -D /dev/ttyACM0
# Or
screen /dev/ttyACM0 115200
```

### Template CMakeLists.txt
```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(exercise_name)
target_sources(app PRIVATE src/main.c)
```

### Template prj.conf
```ini
CONFIG_SERIAL=y
CONFIG_CONSOLE=y
CONFIG_UART_CONSOLE=y
CONFIG_PRINTK=y
CONFIG_LOG=y

# Add as needed:
# CONFIG_HEAP_MEM_POOL_SIZE=16384
# CONFIG_NUM_PREEMPT_PRIORITIES=16
```

---

## 📊 Progress Tracking

Mark off as you complete:

- [ ] Exercise 2: Multi-threading
- [ ] Exercise 3: Synchronization  
- [ ] Exercise 4: Timers and Work Queues
- [ ] Exercise 5: Memory Management

**Estimated Time**: 1-2 weeks (2-3 hours per exercise)

---

## 🎓 Learning Strategy

1. **Read documentation first** - Don't jump into coding blind
2. **Start simple** - Get basic version working, then add features
3. **Use printk liberally** - Understand what's happening
4. **Break things intentionally** - Remove mutex, see race condition
5. **Measure and profile** - Use cycle counters, timing
6. **Ask questions** - I'm here to explain concepts, not write code

---

## 🚀 After Completing Phase 1

You'll be ready for **Phase 3: Image Processing**!

**Why these exercises matter for vision**:
- Threading → Process frames in parallel
- Sync → Coordinate camera capture and processing  
- Timers → Frame rate control, periodic capture
- Memory → Framebuffer management (large allocations!)

---

**Start with Exercise 2: Threading. Let me know when you're ready or if you have questions!** 🎯

