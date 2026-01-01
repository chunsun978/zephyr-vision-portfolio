# Exercise 3: Sobel Edge Detection

**Goal:** Implement complete Sobel edge detector with gradient magnitude and thresholding

**Difficulty:** Medium
**Estimated Time:** 3-4 hours
**Prerequisites:** Completed Exercise 1 (Grayscale) and Exercise 2 (Convolution)

---

## 📚 What is Edge Detection?

**Edges** are places in an image where brightness changes rapidly. Edge detection is fundamental to:
- Object recognition
- Image segmentation
- Feature extraction
- Motion tracking

**Sobel Operator** finds edges by computing gradients (rate of change) in X and Y directions.

---

## 🎯 Theory

### **Step 1: Compute Gradients**

Apply Sobel kernels (you did this in Exercise 2!):

```
Sobel X (vertical edges):        Sobel Y (horizontal edges):
[-1  0  1]                        [-1 -2 -1]
[-2  0  2]                        [ 0  0  0]
[-1  0  1]                        [ 1  2  1]
```

- **Gx**: Gradient in X direction (vertical edges)
- **Gy**: Gradient in Y direction (horizontal edges)

### **Step 2: Compute Magnitude**

**Exact formula:**
```
Magnitude = sqrt(Gx² + Gy²)
```

**Fast approximation:**
```
Magnitude ≈ |Gx| + |Gy|
```

**Better approximation:**
```
Magnitude ≈ max(|Gx|, |Gy|) + 0.5 × min(|Gx|, |Gy|)
```

### **Step 3: Thresholding**

Convert gradient magnitude to binary edges:
```
If (magnitude > threshold) → white (255)
Else → black (0)
```

---

## 🔧 Your Tasks

### **Part A: Gradient Magnitude (Exact)**

Implement `compute_magnitude_exact()`:

```c
for each pixel:
    magnitude = sqrt(gx[i]² + gy[i]²)
    clamp to 0-255
    store result
```

**Challenges:**
- Gx and Gy are **signed** (int16_t, can be negative!)
- Need to square them (always positive)
- sqrt() is expensive (uses <math.h>)

### **Part B: Gradient Magnitude (Fast)**

Implement `compute_magnitude_fast()`:

```c
for each pixel:
    magnitude = |gx[i]| + |gy[i]|
    clamp to 0-255
    store result
```

**Why faster:**
- No multiplication (gx²)
- No square root
- Just absolute values and addition

**Tradeoff:**
- ~30-40% less accurate
- 5-10× faster!
- Often good enough for embedded systems

### **Part C: Thresholding**

Implement `apply_threshold()`:

```c
for each pixel:
    if (src[i] > threshold)
        dst[i] = 255  // white (edge)
    else
        dst[i] = 0    // black (no edge)
```

---

## 🏗️ Build and Run

```bash
cd /home/pi/projects/embedded-vision-processing/vision-algorithms/ex3_edge_detection

# Build
make

# Run with default threshold (50)
./edges ../../test_images/input.jpg

# Run with custom threshold
./edges ../../test_images/input.jpg 30    # More edges
./edges ../../test_images/input.jpg 100   # Fewer edges
```

---

## 📊 Expected Output

You'll generate 4 images:

1. **magnitude_exact.jpg** - Gradient strength (exact formula)
2. **magnitude_fast.jpg** - Gradient strength (fast approximation)
3. **edges_exact.jpg** - Binary edges (exact)
4. **edges_fast.jpg** - Binary edges (fast)

**Visual Comparison:**
- Magnitude images: Edges appear bright, flat regions dark
- Binary edges: Black and white only
- Exact vs Fast: Should look very similar!

---

## 💡 Key Concepts

### **1. Why Square the Gradients?**

```
Gx = -100 (strong left edge)
Gx² = 10000 (always positive!)
```

Without squaring, negative and positive gradients cancel out!

### **2. Why Absolute Values Work**

```
|Gx| = 100 (magnitude of change)
|Gy| = 80
|Gx| + |Gy| = 180 (total change)
```

Absolute values also make everything positive, simpler math!

### **3. Choosing the Threshold**

**Too low (10-20):**
- Many edges detected
- Lots of noise
- Cluttered result

**Just right (40-70):**
- Main edges clear
- Noise suppressed
- Balanced

**Too high (150+):**
- Only strongest edges
- Missing important details
- Sparse result

---

## 🚀 Optimization Tips

### **Fast Magnitude Formula**

```c
// Simple (what you'll start with)
magnitude = abs(gx) + abs(gy);

// Better accuracy (try after)
int abs_gx = abs(gx);
int abs_gy = abs(gy);
int max_val = (abs_gx > abs_gy) ? abs_gx : abs_gy;
int min_val = (abs_gx <= abs_gy) ? abs_gx : abs_gy;
magnitude = max_val + (min_val >> 1);  // >> 1 is same as / 2
```

### **Bit Shift Trick**

```c
// Instead of:
magnitude = max_val + (min_val * 0.5);

// Use:
magnitude = max_val + (min_val >> 1);  // Much faster!
```

---

## ✅ Success Criteria

- [ ] Exact magnitude shows edges clearly
- [ ] Fast magnitude looks similar to exact
- [ ] Binary edges highlight boundaries
- [ ] Different thresholds produce expected results
- [ ] Fast method is 5-10× faster than exact
- [ ] No crashes at image edges (zero padding works!)

---

## 📝 Questions to Answer

As you implement, think about:

1. **Why do we compute both Gx and Gy?**
   - Each captures edges in different directions
   - Combined gives full edge information

2. **What's the tradeoff: exact vs fast?**
   - Exact: More accurate, slower
   - Fast: Less accurate, much faster
   - For embedded: fast is often good enough!

3. **How to choose threshold automatically?**
   - Otsu's method (bonus exercise!)
   - Analyzes histogram
   - Finds optimal separation

4. **What happens at image edges?**
   - Zero padding from Exercise 2!
   - Edge pixels use partial kernel

---

## 🎓 What You'll Learn

- **Gradient computation** - Foundation of many vision algorithms
- **Approximation techniques** - Trading accuracy for speed
- **Thresholding** - Converting continuous to binary
- **Performance optimization** - Avoiding expensive operations

---

## 🔗 Next Steps

After completing Exercise 3:

1. **Exercise 4**: Motion Detection (frame differencing)
2. **Port to STM32**: Real-time edge detection on embedded!
3. **Advanced**: Non-maximum suppression, Canny edge detector

---

## 🌟 BONUS: Otsu's Method

If you finish early, implement automatic threshold selection!

**Algorithm:**
```
1. Build histogram of magnitude image (256 bins)
2. For each possible threshold (0-255):
   - Compute inter-class variance
3. Select threshold with maximum variance
```

This finds the threshold that best separates edges from background.

---

**Ready to code!** Open `src/edges.c` and implement the three functions:
1. `compute_magnitude_exact()`
2. `compute_magnitude_fast()`
3. `apply_threshold()`

Good luck! 🚀

