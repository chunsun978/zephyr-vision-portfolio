# Exercise 1: Grayscale Conversion

## 🎯 Objective
Convert RGB images to grayscale using **pure C** and **integer math only** (no floating point).

## 📖 Theory

### Why Weighted Average?
Human eyes have different sensitivity to colors:
- **Most sensitive**: Green (🟢)
- **Medium**: Red (🔴)
- **Least**: Blue (🔵)

**Standard formula:**
```
Grayscale = 0.299×R + 0.587×G + 0.114×B
```

**NOT** just `(R+G+B)/3` - that would look wrong!

### Fixed-Point Optimization
For embedded systems (no FPU or faster performance):

```c
// Floating point (slow):
gray = (int)(0.299*R + 0.587*G + 0.114*B);

// Fixed-point (fast):
gray = (77*R + 150*G + 29*B) >> 8;

// Why? 77/256 ≈ 0.299, 150/256 ≈ 0.587, 29/256 ≈ 0.114
// Bitshift >> 8 is MUCH faster than division!
```

## 🚀 Your Tasks

### Part A: Image I/O ✅
Already provided - just load/save JPG files.

### Part B: Naive Implementation
Implement `rgb_to_gray_naive()`:
1. Loop through every pixel
2. Extract R, G, B values
3. Calculate weighted average (float math OK)
4. Store result

### Part C: Optimized Implementation
Implement `rgb_to_gray_optimized()`:
1. Same algorithm
2. Use **integer math only**
3. Replace multiplication+division with shift

### Part D: Benchmark
Compare naive vs optimized:
- Which is faster?
- By how much?
- Does it achieve real-time (30 FPS)?

## 🔧 Build & Run

```bash
cd ~/projects/embedded-vision-processing/vision-algorithms/ex1_grayscale

# Compile
make

# Run
./grayscale ../../test_images/input.jpg

# Or
make run

# Check output
ls -lh output/
```

## ✅ Success Criteria

1. **Correctness**: Output looks like proper grayscale
2. **Performance**: <100ms for 1920x1080 on Pi4
3. **No floating point**: Integer math only in optimized version
4. **Understanding**: You can explain WHY weighted average matters

## 💡 Hints

**Pixel layout in memory:**
```
RGB RGB RGB ...
012 345 678 ...

Pixel 0: R=data[0], G=data[1], B=data[2]
Pixel 1: R=data[3], G=data[4], B=data[5]
...
```

**Loop structure:**
```c
for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
        int idx = (y * width + x) * channels;
        uint8_t r = src[idx + 0];
        uint8_t g = src[idx + 1];
        uint8_t b = src[idx + 2];
        
        // Your calculation here
        uint8_t gray = ???;
        
        // Store as grayscale (R=G=B=gray)
        dst[idx + 0] = gray;
        dst[idx + 1] = gray;
        dst[idx + 2] = gray;
    }
}
```

## 📝 Questions to Answer (in your code comments)

1. Why is weighted average better than simple average?
2. What's the performance difference (naive vs optimized)?
3. Could you optimize further? How?
4. What if you had 4 channels (RGBA)?

---

Ready? Open `src/grayscale.c` and start coding! 💪

