# Zephyr RTOS & Embedded Vision Portfolio

**Real-time embedded systems development with Zephyr RTOS and computer vision algorithms**

[![Platform](https://img.shields.io/badge/RTOS-Zephyr-blue)](https://zephyrproject.org/)
[![Hardware](https://img.shields.io/badge/platform-STM32H7-green)](https://www.st.com/en/microcontrollers-microprocessors/stm32h7-series.html)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)

---

## 🎯 **Overview**

This repository demonstrates hands-on experience with:
- **Zephyr RTOS**: Multi-threading, synchronization, timers, memory management
- **Embedded Vision**: Image processing algorithms in C
- **Real-Time Systems**: Thread scheduling, inter-task communication, resource management
- **STM32 Development**: ARM Cortex-M7 embedded programming

All code is tested on **STM32H7B3I-DK Discovery Kit** hardware.

---

## 📦 **What's Included**

### 1. **Zephyr RTOS Fundamentals** (`zephyr-exercises/`)

Hands-on exercises demonstrating core Zephyr concepts:

#### **Multi-Threading** (`ex2_threading/`)
- Thread creation with different priorities
- Preemptive scheduling behavior
- Stack allocation and management
- Priority-based execution flow

**Key Concepts:**
```c
// Thread creation with priority-based scheduling
k_thread_create(&thread_data, thread_stack, STACK_SIZE,
                thread_entry, NULL, NULL, NULL,
                PRIORITY, 0, K_NO_WAIT);
```

---

#### **Synchronization Primitives** (`ex3_sync/`)
- **Mutexes**: Protecting shared resources, preventing race conditions
- **Semaphores**: Producer-consumer patterns, signaling between threads
- **Message Queues**: Inter-thread communication with data passing

**Demonstrates:**
- Race condition identification and resolution
- When to use mutex vs semaphore vs message queue
- Thread-safe data access patterns

```c
// Mutex for shared resource protection
k_mutex_lock(&data_mutex, K_FOREVER);
shared_counter++;
k_mutex_unlock(&data_mutex);

// Semaphore for producer-consumer
k_sem_give(&data_ready);        // Producer signals
k_sem_take(&data_ready, K_FOREVER);  // Consumer waits
```

---

#### **Timers & Work Queues** (`ex4_timers/`)
- Periodic timer implementation
- Deferred work processing
- System vs custom work queues
- ISR best practices (fast callbacks)

**Real-Time Patterns:**
```c
// Fast ISR/timer callback
void timer_callback(struct k_timer *timer) {
    k_work_submit(&processing_work);  // Defer heavy work
}

// Work handler does actual processing
void work_handler(struct k_work *work) {
    // Heavy processing here
}
```

---

#### **Memory Management** (`ex5_memory/`)
- **Memory Pools**: Fixed-size block allocation
- **Memory Slabs**: Fast, deterministic allocation for RT systems
- **Heap Allocation**: Dynamic memory with `k_malloc`/`k_free`

**Demonstrates:**
- Trade-offs: pool vs slab vs heap
- Memory fragmentation prevention
- Real-time allocation strategies
- Memory leak detection

---

### 2. **Embedded Vision Algorithms** (`vision-algorithms/`)

Computer vision algorithms implemented in C:

#### **Grayscale Conversion** (`ex1_grayscale/`)
- RGB to grayscale transformation
- Weighted luminance method (ITU-R BT.601)
- Direct pixel manipulation

```c
// Grayscale conversion
gray = 0.299*R + 0.587*G + 0.114*B;
```

---

#### **2D Convolution** (`ex2_convolution/`)
- Convolution kernel operations
- Image filtering fundamentals
- Gaussian blur implementation
- Edge-aware processing

**Demonstrates:**
- Sliding window algorithms
- Kernel mathematics
- Boundary handling strategies

---

#### **Edge Detection** (`ex3_edge_detection/`)
- Sobel operator implementation
- Gradient magnitude calculation
- Edge orientation
- Prewitt and Scharr filters

```c
// Sobel edge detection
Gx = convolution(image, sobel_x_kernel);
Gy = convolution(image, sobel_y_kernel);
magnitude = sqrt(Gx*Gx + Gy*Gy);
```

---

#### **Motion Detection** (`ex4_motion_detect/`)
- Frame differencing
- Background subtraction
- Threshold-based motion detection
- Region of interest analysis

---

## 🛠️ **Build & Run**

### Prerequisites
```bash
# Zephyr SDK and dependencies
# See: https://docs.zephyrproject.org/latest/develop/getting_started/

# Hardware: STM32H7B3I-DK Discovery Kit
```

### Build Zephyr Examples
```bash
cd zephyr-exercises/phase1-fundamentals/ex2_threading
west build -b stm32h7b3i_dk
west flash

# Monitor output
minicom -D /dev/ttyACM0
```

### Build Vision Algorithms
```bash
cd vision-algorithms/ex1_grayscale
make
./grayscale input.jpg output.jpg
```

---

## 🧪 **Testing Methodology**

All Zephyr exercises include:
- ✅ Real hardware validation (STM32H7B3I-DK)
- ✅ Serial console output for debugging
- ✅ Timing measurements (`k_cycle_get_32()`)
- ✅ Resource usage verification

Vision algorithms tested with:
- ✅ Multiple image sizes (640x480, 1920x1080)
- ✅ Different formats (RGB24, RGBA32)
- ✅ Edge cases (boundaries, empty images)
- ✅ Visual validation of output

---

## 📚 **Key Skills Demonstrated**

### **Zephyr RTOS Expertise:**
- ✅ Multi-threaded application design
- ✅ Real-time scheduling and priorities
- ✅ Synchronization primitives (mutex, semaphore, msgq)
- ✅ Timer-based periodic tasks
- ✅ Work queue patterns (deferred processing)
- ✅ Memory management strategies
- ✅ Device tree configuration

### **Embedded C Programming:**
- ✅ ARM Cortex-M7 development
- ✅ Pointer arithmetic and direct memory access
- ✅ Optimized algorithms for embedded systems
- ✅ Resource-constrained programming
- ✅ Fixed-point vs floating-point trade-offs

### **Computer Vision Fundamentals:**
- ✅ Image representation and pixel formats
- ✅ Convolution and kernel operations
- ✅ Edge detection algorithms
- ✅ Motion detection techniques
- ✅ Real-time image processing patterns

### **Professional Practices:**
- ✅ Modular code organization
- ✅ Clear documentation with examples
- ✅ Build system configuration (west, Make)
- ✅ Hardware validation
- ✅ Performance measurement and optimization

---

## 🏗️ **Architecture Overview**

### **Zephyr Application Pattern**

```
┌─────────────────────────────────────────────┐
│           Application Layer                 │
│  - Main thread                              │
│  - Worker threads                           │
│  - Application logic                        │
└─────────────────────────────────────────────┘
              ↕
┌─────────────────────────────────────────────┐
│         Zephyr Kernel Services              │
│  - Thread scheduler                         │
│  - Synchronization primitives               │
│  - Timers and work queues                   │
│  - Memory management                        │
└─────────────────────────────────────────────┘
              ↕
┌─────────────────────────────────────────────┐
│            Hardware (STM32H7)               │
│  - ARM Cortex-M7 @ 280MHz                   │
│  - 1MB SRAM, 2MB Flash                      │
│  - Peripherals (UART, TIM, DMA)             │
└─────────────────────────────────────────────┘
```

### **Vision Processing Pipeline**

```
Input Image → Preprocessing → Algorithm → Post-processing → Output
     ↓             ↓              ↓             ↓              ↓
  RGB data    Grayscale     Convolution   Threshold     Visualization
            Color space      Edge detect   Filtering
            conversion       Motion detect  Enhancement
```

---

## 📁 **Repository Structure**

```
zephyr-vision-portfolio/
├── zephyr-exercises/
│   └── phase1-fundamentals/
│       ├── ex2_threading/          # Multi-threading
│       ├── ex3_synchronization/    # Mutex, semaphore, msgq
│       ├── ex4_timers/             # Timers and work queues
│       └── ex5_memory/             # Memory management
│
├── vision-algorithms/
│   ├── ex1_grayscale/              # RGB to grayscale
│   ├── ex2_convolution/            # Kernel operations
│   ├── ex3_edge_detection/         # Sobel, Prewitt
│   └── ex4_motion_detect/          # Frame differencing
│
├── docs/                           # Additional documentation
├── README.md                       # This file
├── LICENSE
└── .gitignore
```

---

## 🔗 **Technologies Used**

- **RTOS:** Zephyr Project 3.x
- **Hardware:** STM32H7B3I-DK (ARM Cortex-M7, 280MHz)
- **Build Tools:** West, CMake, Make, GCC
- **Languages:** C (embedded), Python (host utilities)
- **Concepts:** Real-time systems, multi-threading, synchronization, image processing

---

## 🎓 **Learning Approach**

Each exercise follows the pattern:
1. **Read documentation** - Understand concepts first
2. **Implement from scratch** - No copy-paste learning
3. **Break things intentionally** - Understand failure modes
4. **Measure and profile** - Use cycle counters, timing
5. **Document learnings** - Code comments explain "why"

This hands-on approach ensures deep understanding, not superficial familiarity.

---

## 🚀 **Future Enhancements**

Planned additions:
- Camera integration (image capture pipeline)
- DMA-based image transfer
- Real-time video processing
- Neural network inference (TensorFlow Lite Micro)
- FPGA acceleration exploration

---

## 👤 **Author**

**Chun Sun**  
Embedded Systems Engineer | Zephyr RTOS & Real-Time Systems

- 📧 Email: chunsun978@gmail.com
- 💼 LinkedIn: [linkedin.com/in/chun-sun-1632651b](https://linkedin.com/in/chun-sun-1632651b)
- 🐙 GitHub: [@chunsun978](https://github.com/chunsun978)

---

## 📜 **License**

MIT License - See LICENSE file for details

---

**⭐ If you find this useful, please star the repository!**

