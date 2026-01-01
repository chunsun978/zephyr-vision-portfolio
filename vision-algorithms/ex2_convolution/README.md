# Exercise 2: 2D Convolution

**Goal:** Implement 2D convolution from scratch - the foundation of most image processing operations!

**Difficulty:** Medium
**Estimated Time:** 3-5 hours
**Prerequisites:** Completed Exercise 1 (Grayscale)

---

## 📚 What is Convolution?

**Convolution** is a mathematical operation where you slide a small matrix (kernel) across an image, multiplying overlapping values and summing the results.

### Simple Example (3x3 Blur):

```
Image patch:        Blur kernel:        Result:
[100 110 120]       [1  2  1]
[105 115 125]   ×   [2  4  2]    →    115 (blurred center pixel)
[110 120 130]       [1  2  1]
                    ─────────
                    Divide by 16
```

**Why it matters:**
- Blur (smoothing)
- Sharpen (enhance details)
- Edge detection (find boundaries)
- Many more image processing operations!

---

## 🎯 Your Tasks

### Part A: Implement Basic Convolution

Implement `convolve_3x3()` function:

**Algorithm:**
```c
For each pixel (x, y):
    sum = 0
    For each kernel position (i, j) from -1 to 1:
        sum += image[x+i][y+j] * kernel[i+1][j+1]
    output[x, y] = sum / divisor
```

**Edge Handling:**
- **Zero padding** (simplest): Assume 0 outside image
- **Mirror**: Reflect pixels at boundaries
- **Clamp**: Use edge pixel values

Start with zero padding!

### Part B: Test Different Kernels

Test your implementation with:
1. **Blur** - Makes image smoother
2. **Sharpen** - Enhances edges
3. **Edge Detection** - Highlights boundaries (Sobel)

### Part C: Optimize

Implement `convolve_3x3_optimized()`:
- Process interior pixels without bounds checking
- Use pointer arithmetic
- Unroll loops (3x3 is small)
- Target: 2-3× faster!

---

## 🔧 Build and Run

```bash
cd /home/pi/projects/embedded-vision-processing/vision-algorithms/ex2_convolution

# Build
make

# Run
./convolve ../../test_images/input.jpg

# Clean
make clean
```

---

## 📊 Expected Results

**Blur:**
- Image becomes smoother
- Noise reduced
- Details softened

**Sharpen:**
- Edges enhanced
- Image looks crisper
- Can amplify noise

**Edge Detection:**
- Boundaries highlighted
- Interior regions dark
- Shows gradient direction (X or Y)

---

## 💡 Key Concepts

### 1. Why Divisor?

Without division, the result can overflow:
```
Blur kernel sum = 1+2+1+2+4+2+1+2+1 = 16
If we don't divide by 16, bright pixels → overflow!
```

### 2. Edge Handling Strategies

```
Image:      Zero Pad:      Mirror:        Clamp:
[A B C]     [0 0 0 0 0]    [A A B C C]    [A A B C C]
[D E F]     [0 A B C 0]    [A A B C C]    [A A B C C]
[G H I]     [0 D E F 0]    [D D E F F]    [D D E F F]
            [0 G H I 0]    [G G H I I]    [G G H I I]
            [0 0 0 0 0]    [G G H I I]    [G G H I I]
```

### 3. Common Kernels

**Identity** (no change):
```
[0  0  0]
[0  1  0]
[0  0  0]
```

**Blur** (Gaussian-like):
```
[1  2  1]
[2  4  2]   ÷ 16
[1  2  1]
```

**Sharpen**:
```
[ 0 -1  0]
[-1  5 -1]
[ 0 -1  0]
```

**Sobel X** (vertical edges):
```
[-1  0  1]
[-2  0  2]
[-1  0  1]
```

**Sobel Y** (horizontal edges):
```
[-1 -2 -1]
[ 0  0  0]
[ 1  2  1]
```

---

## 🚀 Hints

### Starting Implementation

```c
void convolve_3x3(uint8_t *dst, const uint8_t *src, int width, int height,
                  const int8_t kernel[3][3], int divisor)
{
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int sum = 0;

            // Convolve 3x3 neighborhood
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int px = x + kx;
                    int py = y + ky;

                    // Zero padding (handle edges)
                    if (px >= 0 && px < width && py >= 0 && py < height) {
                        int pixel_value = src[py * width + px];
                        int kernel_value = kernel[ky + 1][kx + 1];
                        sum += pixel_value * kernel_value;
                    }
                    // else: assume 0 (zero padding)
                }
            }

            // Normalize and clamp
            sum = sum / divisor;
            if (sum < 0) sum = 0;
            if (sum > 255) sum = 255;

            dst[y * width + x] = (uint8_t)sum;
        }
    }
}
```

### Optimization Ideas

**Interior vs Edges:**
```c
// Fast path: interior pixels (no bounds checking)
for (y = 1; y < height-1; y++) {
    for (x = 1; x < width-1; x++) {
        // No bounds checking needed!
        // Can unroll loops, use pointer arithmetic
    }
}

// Slow path: edge pixels (with bounds checking)
// Handle top row, bottom row, left column, right column
```

---

## 📝 Questions to Answer

As you implement, answer these in your code comments:

1. **Why do we need a divisor?** What happens without it?
2. **Which edge handling works best?** Why?
3. **What's the performance difference?** Basic vs optimized
4. **Can you make it 10× faster?** How?
5. **What happens with negative kernel values?** (edge detection)

---

## ✅ Success Criteria

- [ ] Blur makes image smoother
- [ ] Sharpen enhances edges
- [ ] Edge detection highlights boundaries
- [ ] Results look correct (compare visually)
- [ ] No artifacts at edges
- [ ] Optimized version is 2-3× faster
- [ ] Can process 640×480 at 30 FPS (on Pi4)

---

## 🎓 What You'll Learn

- Core image processing technique
- Trade-offs: quality vs performance
- Edge handling strategies
- Loop optimization
- Memory access patterns
- Fixed-point math in practice

---

## 🔗 Next Steps

After completing this exercise:

1. **Exercise 3**: Edge Detection (Sobel + magnitude)
2. **Exercise 4**: Motion Detection
3. **Port to STM32H7**: Display on LVGL screen!

---

## 📚 Resources

- Digital Image Processing by Gonzalez & Woods (Chapter 3)
- [Wikipedia: Kernel (image processing)](https://en.wikipedia.org/wiki/Kernel_(image_processing))
- Your Exercise 1 code (grayscale conversion)

---

**Ready to code!** Open `src/convolve.c` and start implementing! 🚀

