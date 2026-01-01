# Exercise 4: Motion Detection

**Goal:** Detect motion by comparing consecutive frames

**Difficulty:** Medium-Hard
**Estimated Time:** 4-6 hours
**Prerequisites:** Completed Exercises 1-3

---

## 📚 What is Motion Detection?

**Motion** = change between consecutive frames in a video sequence.

**Applications:**
- Security cameras
- Traffic monitoring
- Gesture recognition
- Activity tracking

---

## 🎯 Theory

### **Basic Algorithm:**

```
1. Capture Frame[t] and Frame[t-1]
2. Convert both to grayscale
3. Compute difference: Diff = |Frame[t] - Frame[t-1]|
4. Apply threshold: if Diff > threshold → motion detected
5. Find moving objects (blob detection)
```

### **Improvements:**
- Apply Gaussian blur to reduce noise
- Morphological operations (erosion/dilation) to clean up
- Track moving objects frame-to-frame

---

## 🔧 Implementation Options

### **Option A: Two Static Images** (Simpler)
Compare two similar images to detect differences

### **Option B: Video Processing** (Advanced)
Process video file or camera stream frame-by-frame

**Recommended:** Start with Option A, then move to Option B if time permits

---

## 📝 Key Functions to Implement

1. **Frame Differencing**
   ```c
   compute_difference(dst, frame1, frame2, width, height)
   ```

2. **Morphological Operations**
   ```c
   erode(dst, src, width, height)      // Remove noise
   dilate(dst, src, width, height)     // Fill gaps
   ```

3. **Blob Detection**
   ```c
   find_blobs(blobs, binary_img, width, height)
   draw_bounding_box(img, blob)
   ```

---

## ⚠️ Note

This exercise is **more complex** than the previous ones because it requires:
- Multiple input images/frames
- More sophisticated algorithms
- Optional: video file handling

**Recommendation:**
- **Implement Exercise 3 first** (edge detection)
- **Then port Exercises 1-3 to STM32**
- **Come back to Exercise 4** if needed

Motion detection on STM32 with camera input would be an excellent final project!

---

## 🚀 Quick Start (If You Want To Try)

**Prepare test images:**
```bash
# Capture two frames from Pi camera
cd ~/projects/embedded-vision-processing/pi4-camera/scripts
python3 camera_setup.py  # Capture frame1
# Move something
python3 camera_setup.py  # Capture frame2

# Copy to test folder
cp output/captures/frame1.jpg ../../vision-algorithms/test_images/
cp output/captures/frame2.jpg ../../vision-algorithms/test_images/
```

---

**This exercise is OPTIONAL for now.** Focus on Exercise 3 and STM32 porting first! 🎯

