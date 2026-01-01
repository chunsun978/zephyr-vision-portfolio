# Exercise 5: Memory Management

## 🎯 Learning Objectives

By the end of this exercise, you will understand:
- ⭐ **Memory slabs** (fixed-size, FASTEST, perfect for real-time!)
- Memory blocks (multiple fixed sizes, replaces deprecated pools)
- Heap allocation (k_malloc/k_free, flexible but slow)
- When to use each method
- How to detect memory leaks
- Performance characteristics of each approach

## 📚 Required Reading (15-20 minutes)

**Read these BEFORE coding:**
1. https://docs.zephyrproject.org/latest/kernel/memory_management/slabs.html ⭐ **START HERE!**
2. https://docs.zephyrproject.org/latest/kernel/memory_management/heap.html
3. https://docs.zephyrproject.org/latest/services/mem_mgmt/mem_blocks.html
4. **IMPORTANT:** Memory Pools (`k_mem_pool`) were **REMOVED in Zephyr 3.0+**! Use slabs or blocks instead.

## 🏗️ Project Structure

```
ex5_memory/
├── CMakeLists.txt         ✅ Ready
├── prj.conf               ✅ Ready (includes shell for debugging!)
├── src/
│   └── main.c             📝 Has TODOs - implement each part
└── README.md              📖 This file
```

## 📝 What You Need to Implement

The `main.c` file has scaffolding with **5 parts** for you to complete:

### Part A: Memory Slabs ⭐ START HERE!
**Goal:** Fixed-size allocation (FAST and deterministic!)

**Your Tasks:**
1. Define memory slab with `K_MEM_SLAB_DEFINE()`
2. Allocate blocks with `k_mem_slab_alloc()`
3. Measure allocation speed with `k_cycle_get_32()`
4. Free blocks with `k_mem_slab_free()`
5. Allocate all blocks, verify correct failure handling

### Part B: Memory Blocks (Replaces old pools!)
**Goal:** Multiple fixed sizes from different groups

**Your Tasks:**
1. Define memory blocks with `SYS_MEM_BLOCKS_DEFINE()`
2. Create multiple groups (64B, 256B, 1KB)
3. Allocate blocks with `sys_mem_blocks_alloc()`
4. Use the memory (write test data)
5. Free blocks with `sys_mem_blocks_free()`

### Part C: Heap Allocation
**Goal:** Standard malloc/free (flexible but slower)

**Your Tasks:**
1. Allocate with `k_malloc()`
2. Free with `k_free()`
3. Test various sizes (32, 64, 128, 256 bytes)
4. Run 1000 alloc/free cycles
5. Verify NO memory leaks (use shell command!)

### Part D: Performance Benchmark
**Goal:** Compare all three methods

**Your Tasks:**
1. Measure allocation time for each method
2. Measure deallocation time for each method
3. Run 1000 cycles for each
4. Create comparison table
5. Understand WHY slabs are fastest

### Part E: Multi-threaded Test
**Goal:** Multiple threads allocating concurrently

**Your Tasks:**
1. Create 3 threads
2. Each thread allocates and frees 10 times
3. Verify thread safety
4. Check for memory leaks after all threads complete

## 🔨 How to Build and Run

### 1. Navigate and activate environment
```bash
cd ~/projects/embedded-vision-processing
source zephyr-venv/bin/activate
export ZEPHYR_BASE=~/projects/embedded-vision-processing/zephyr-apps/zephyr
cd zephyr-exercises/phase1-fundamentals/ex5_memory
```

### 2. Build
```bash
west build -b stm32h7b3i_dk
```

### 3. Flash
```bash
west flash
```

### 4. Monitor with shell access
```bash
screen /dev/ttyACM0 115200
```

**IMPORTANT:** This exercise enables the kernel shell! You can use commands:
- `kernel heap` - Show heap statistics
- `kernel stacks` - Show thread stack usage
- `help` - See all available commands

## 📊 Expected Output

```
╔════════════════════════════════════════╗
║  Exercise 5: Memory Management         ║
╚════════════════════════════════════════╝

=== Part A: Memory Slabs ===
Slab allocation: 20 cycles (FAST!)
Allocated all 8 blocks
Block 9 allocation failed (expected - slab full)
Performance: 100 alloc/free pairs in 3500 cycles
⭐ FASTEST - Perfect for real-time!

=== Part B: Memory Blocks ===
Allocated from small_blocks (64B): success
Allocated from medium_blocks (256B): success
Allocated from large_blocks (1KB): success
Block allocation: 51 cycles (fast!)
Freed all blocks successfully

=== Part C: Heap Allocation ===
Heap test: 1000 alloc/free cycles
Initial heap free: 16384 bytes
Final heap free: 16384 bytes
NO MEMORY LEAKS ✓

=== Part D: Performance Comparison ===
Method  | Alloc (cycles) | Free (cycles) | Total (1000x)
--------|----------------|---------------|---------------
Slab    | 20             | 15            | 35,000  ⭐ FASTEST
Blocks  | 51             | 41            | 92,000
Heap    | 520            | 100           | 620,000

=== Part E: Multi-Threaded Access ===
Thread 1 started
Thread 2 started
Thread 3 started
Thread 1 completed: 10/10 allocations
Thread 2 completed: 10/10 allocations
Thread 3 completed: 10/10 allocations
Multi-threaded test complete ✓

═══════════════════════════════════════
         EXERCISE COMPLETE!
═══════════════════════════════════════
```

## 🧪 Shell Commands to Try

While the program is running, try these in the serial console:

```bash
uart:~$ kernel heap
Heap: 16384 total, 12456 free, 3928 used

uart:~$ kernel stacks
Thread           Stack size  Current usage  Maximum usage
main                  4096           512           1024
shell_uart            2048           256            512
...

uart:~$ help
Available commands:
  kernel : Kernel commands
  help   : Show this help
  ...
```

## ❓ Questions to Answer

Answer these **in comments** at the end of main.c:

1. **When would you use memory blocks vs memory slab?**
   - Blocks: Multiple fixed sizes needed (64B, 256B, 1KB packets)
   - Slab: All blocks same size (framebuffers!)

2. **Which is fastest and why?**
   - Measure and explain the difference between slab, blocks, and heap

3. **What is memory fragmentation?**
   - Which method is most susceptible?
   - Why does heap fragment but slab doesn't?

4. **For framebuffers in vision system, which to use?**
   - Think: All frames same size, real-time requirement
   - Why is slab the BEST choice?

5. **How to detect memory leaks?**
   - Shell commands, monitoring, systematic testing

6. **Can you k_malloc() in an ISR?**
   - Think: ISRs can't block, malloc might block

7. **What happened to memory pools?**
   - When were they removed and what replaced them?

## 🎓 Key Concepts

### Memory Allocation Strategies (Modern Zephyr 3.0+)

| Method | Speed | Predictable | Use Case |
|--------|-------|-------------|----------|
| **Slab** | ⚡⚡⚡ Fastest | ✅ Yes (O(1)) | ⭐ Framebuffers, same-size buffers |
| **Blocks** | ⚡⚡ Fast | ✅ Yes (O(1)) | Multiple fixed sizes (replaces pools) |
| **Heap** | ⚡ Slowest | ❌ No | Convenience, not real-time |

### For Real-Time Systems

**DO:** Use slabs for fixed-size (BEST!)
```c
K_MEM_SLAB_DEFINE(framebuffers, 320*240*2, 4, 4);
void *fb;
k_mem_slab_alloc(&framebuffers, &fb, K_NO_WAIT);
// ⚡ Always same speed (~20 cycles!)
```

**DO:** Use blocks for multiple sizes
```c
SYS_MEM_BLOCKS_DEFINE(packets, 256, 10, 4);
void *pkt;
sys_mem_blocks_alloc(&packets, 1, &pkt);
// ⚡ Fast and predictable (~51 cycles)
```

**DON'T:** Use heap in time-critical code
```c
void *ptr = k_malloc(size);
// ❌ Unpredictable (180-5000 cycles!)
// ❌ Fragments memory
```

### Memory Leak Detection

1. **Track allocations:**
   ```c
   int alloc_count = 0;
   int free_count = 0;
   // Should be equal!
   ```

2. **Use shell:**
   ```bash
   uart:~$ kernel heap
   # Check before and after
   ```

3. **Systematic testing:**
   ```c
   for (int i = 0; i < 1000; i++) {
       void *p = k_malloc(64);
       k_free(p);  // Don't forget!
   }
   ```

## 🧪 Experiments to Try

### 1. Slab vs Heap Speed Test
Allocate 1000 times, measure:
```c
uint32_t start = k_cycle_get_32();
for (int i = 0; i < 1000; i++) {
    void *p = k_mem_slab_alloc(...);
    k_mem_slab_free(...);
}
uint32_t end = k_cycle_get_32();
printk("Slab: %u cycles\n", end - start);

// Repeat with k_malloc/k_free
// Slab should be 5-10x faster!
```

### 2. Fragmentation Demo
```c
// Allocate many different sizes
void *p1 = k_malloc(100);
void *p2 = k_malloc(200);
void *p3 = k_malloc(50);

// Free in different order
k_free(p2);  // Hole in middle!
k_free(p1);
k_free(p3);

// Check heap - is it fragmented?
```

### 3. Allocation Failure Handling
```c
// Allocate until failure
int count = 0;
while (1) {
    void *p = k_mem_slab_alloc(&my_slab, K_NO_WAIT);
    if (p == NULL) break;
    count++;
}
printk("Allocated %d blocks before failure\n", count);
```

## ✅ Completion Checklist

- [ ] Read Zephyr memory management docs (slabs, blocks, heap)
- [ ] Understand that memory pools are DEPRECATED (removed in Zephyr 3.0+)
- [ ] Implement Part A: Memory slabs ⭐
- [ ] Implement Part B: Memory blocks (replaces old pools)
- [ ] Implement Part C: Heap allocation
- [ ] Implement Part D: Performance benchmark
- [ ] Implement Part E: Multi-threaded test
- [ ] Build and flash successfully
- [ ] Run and observe all tests passing
- [ ] Use shell commands (kernel heap, kernel stacks)
- [ ] Answer all 7 questions in main.c
- [ ] **No memory leaks after 1000 cycles** ✅
- [ ] Try at least 2 experiments
- [ ] Understand WHY slabs are best for real-time!

## 🚀 After This Exercise

You'll have completed all Zephyr fundamentals! 🎉

**What you've mastered:**
- ✅ Threading and scheduling
- ✅ Synchronization primitives
- ✅ Timers and work queues
- ✅ Memory management

**Ready for:**
- 🔬 FPGA projects (Arrow SocKit)
- 🎥 Advanced vision processing
- 🤖 Robotics integration
- 📡 Signal/audio processing

## 💡 Tips

- **Start simple:** Get one slab working before adding complexity
- **Measure everything:** Use cycle counters liberally
- **Test failures:** Intentionally run out of memory
- **Use the shell:** It's incredibly useful for debugging
- **Track carefully:** Count allocations vs frees
- **Ask questions:** If something is unclear, ask!

---

**Your job: Implement all the TODOs in main.c!** 💪

Take your time, understand each part, and have fun experimenting with different allocation strategies!

