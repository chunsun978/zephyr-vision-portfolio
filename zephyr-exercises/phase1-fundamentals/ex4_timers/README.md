# Exercise 4: Timers and Work Queues

## 🎯 Learning Objectives

By the end of this exercise, you will understand:
- How to use `k_timer` for periodic callbacks
- Why timer/ISR callbacks must be FAST
- How to use work queues for deferred processing
- Difference between system work queue and custom work queues
- When to use each approach

## 📚 Required Reading (15-20 minutes)

**Read these BEFORE coding:**
1. https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html
2. https://docs.zephyrproject.org/latest/kernel/services/threads/workqueue.html

## 🏗️ Project Structure

```
ex4_timers/
├── CMakeLists.txt         ✅ Ready
├── prj.conf               ✅ Ready
├── src/
│   └── main.c             🔧 Has TODOs for you to complete
└── README.md              📖 This file
```

## 📝 What You Need to Do

The `main.c` file has a complete scaffold with **TODOs** for you to fill in.

### Part A: Periodic Timer (Simple)
**Goal:** Create a timer that fires every 100ms and increments a counter

**Your Tasks:**
1. ✅ Counter variable declared (already done as example)
2. ✅ Timer callback function created (already done)
3. ✅ Timer defined with `K_TIMER_DEFINE()` (already done)
4. ✅ Timer started in main() (already done)

**This part is mostly complete as a working example!**

### Part B: System Work Queue
**Goal:** Timer submits work instead of processing directly

**Your Tasks:**
1. Study the `work_handler()` function - understand what it does
2. The work structure is defined with `K_WORK_DEFINE()`
3. Timer callback submits work with `k_work_submit()`
4. Observe how work runs in different context

**This part is also mostly complete - read and understand the pattern!**

### Part C: Custom Work Queue
**Goal:** Create dedicated thread for processing work

**Your Tasks:**
1. Stack and work queue structure are defined
2. Work queue is initialized and started in main()
3. Timer submits to custom queue with `k_work_submit_to_queue()`

**This part is complete too - study the differences from Part B!**

## 🔨 How to Build and Run

### 1. Navigate to exercise directory
```bash
cd ~/projects/embedded-vision-processing/zephyr-exercises/phase1-fundamentals/ex4_timers
```

### 2. Activate Zephyr environment
```bash
cd ~/projects/embedded-vision-processing
source zephyr-venv/bin/activate
export ZEPHYR_BASE=~/projects/embedded-vision-processing/zephyr-apps/zephyr
cd zephyr-exercises/phase1-fundamentals/ex4_timers
```

### 3. Build for STM32H7B3I-DK
```bash
west build -b stm32h7b3i_dk
```

### 4. Flash to board
```bash
west flash
```

### 5. Monitor serial output
```bash
screen /dev/ttyACM0 115200
```

## 📊 Expected Output

```
=== Exercise 4: Timers and Work Queues ===

--- Part A: Periodic Timer (100ms) ---
Starting timer that fires every 100ms...
After 2 seconds: timer fired 20 times (expected ~20)

--- Part B: Timer + System Work Queue ---
Timer now submits work to system work queue...
Work processed: 10 items
Work processed: 20 items
Work queue processed: 20 items

--- Part C: Custom Work Queue ---
Creating custom work queue with LOW priority...
Custom queue processed: 5 items
Custom queue processed: 10 items
Custom queue processed: 15 items
Custom queue processed: 20 items

=== Summary ===
Part A - Timer counter: 20
Part B - System work queue: 20 items
Part C - Custom work queue: 20 items

Exercise 4 complete! Review the code and answer questions.
```

## ❓ Questions to Answer

At the end of `main.c`, there are questions for you to answer **in comments**:

1. **Why should timer callbacks be fast?**
   - Think about interrupt context vs thread context
   - What happens if timer callback takes 50ms but timer period is 100ms?

2. **What's the difference between system work queue and custom work queue?**
   - When would you use one vs the other?
   - What about priority control?

3. **When would you use delayed work (`k_work_schedule`)?**
   - Example use cases
   - How is it different from timer + work?

4. **How could you measure execution time?**
   - Use `k_cycle_get_32()` before and after
   - Convert cycles to microseconds

5. **What happens if work handler takes longer than timer period?**
   - Work items queue up
   - How would you detect/handle this?

## 🎓 Key Concepts to Understand

### Timer Callbacks (ISR Context)
```c
void timer_callback(struct k_timer *timer)
{
    // Running in ISR context - BE FAST!
    // ✅ OK: Increment counter, set flag
    // ✅ OK: Submit work to queue
    // ❌ BAD: printk() - too slow
    // ❌ BAD: k_sleep() - can't sleep in ISR
    // ❌ BAD: k_mutex_lock() - can't block in ISR
}
```

### Work Handlers (Thread Context)
```c
void work_handler(struct k_work *work)
{
    // Running in thread context - can do more
    // ✅ OK: Process data
    // ✅ OK: printk() - but not too often
    // ✅ OK: k_sleep() - if needed
    // ✅ OK: k_mutex_lock() - can wait
}
```

### System vs Custom Work Queue

**System Work Queue:**
- Shared by entire system
- Priority: Medium (usually)
- Use for: Quick, lightweight tasks

**Custom Work Queue:**
- Dedicated thread
- Priority: YOU control
- Use for: Heavy processing, specific priority needs

## 🧪 Experiments to Try

1. **Timing Experiment**
   - Add `k_busy_wait(1000)` in timer callback - see what happens!
   - Measure with `k_cycle_get_32()` how long things take

2. **Priority Experiment**
   - Change custom work queue priority (try 10, 5, 1)
   - See how it affects scheduling

3. **Overflow Experiment**
   - Make work handler very slow (k_busy_wait(200))
   - See work items queue up
   - Count how many are pending

4. **Delayed Work**
   - Try `k_work_schedule()` instead of `k_work_submit()`
   - Schedule work to run 500ms later

## ✅ Completion Checklist

- [ ] Read Zephyr timer documentation
- [ ] Read Zephyr work queue documentation
- [ ] Build the exercise successfully
- [ ] Flash to STM32H7B3I-DK
- [ ] Observe output - all parts working
- [ ] Understand the code flow for all 3 parts
- [ ] Answer all 5 questions in main.c comments
- [ ] Try at least 2 experiments
- [ ] **Optional:** Add cycle counting to measure performance

## 🚀 Next Steps

After completing this exercise:
1. Answer the questions (write answers in main.c)
2. Show me your observations or ask questions
3. Move to Exercise 5: Memory Management

## 💡 Tips

- **Read before coding** - The framework is mostly complete!
- **Understand, don't just run** - Know WHY each part works
- **Experiment** - Break things intentionally to learn
- **Measure** - Use cycle counting to see actual timings
- **Ask questions** - I'm here to explain concepts!

---

**The code is mostly complete - your job is to UNDERSTAND it!** 🧠

Read through main.c, understand each part, build it, run it, and answer the questions.

