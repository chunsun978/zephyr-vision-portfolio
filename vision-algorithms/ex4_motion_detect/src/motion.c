/*
 * Exercise 4: Motion Detection in Pure C
 *
 * Theory:
 * - Motion = change between consecutive frames
 * - Compute absolute difference: |Frame[t] - Frame[t-1]|
 * - Apply threshold to detect significant changes
 * - Find regions of motion (blobs)
 *
 * Your Tasks:
 * 1. Compute frame difference
 * 2. Apply threshold to get binary motion mask
 * 3. (Optional) Find bounding boxes around motion
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../../lib/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../../lib/stb_image_write.h"

// ============================================================================
// Image Structure and I/O
// ============================================================================

typedef struct {
    uint8_t *data;
    int width;
    int height;
    int channels;
} Image;

Image* load_image(const char *filename) {
    Image *img = malloc(sizeof(Image));

    img->data = stbi_load(filename, &img->width, &img->height, &img->channels, 0);

    if (!img->data) {
        printf("Error: Failed to load image %s\n", filename);
        free(img);
        return NULL;
    }

    printf("✓ Loaded: %s (%dx%d, %d channels)\n", filename, img->width, img->height, img->channels);
    return img;
}

void save_image(const char *filename, Image *img) {
    int result = stbi_write_jpg(filename, img->width, img->height, img->channels, img->data, 90);
    if (result) {
        printf("✓ Saved: %s\n", filename);
    } else {
        printf("✗ Failed to save: %s\n", filename);
    }
}

void free_image(Image *img) {
    if (img) {
        if (img->data) stbi_image_free(img->data);
        free(img);
    }
}

// ============================================================================
// Helper: RGB to Grayscale
// ============================================================================

void rgb_to_gray(uint8_t *dst, const uint8_t *src, int width, int height, int channels)
{
    uint32_t num_pixels = width * height;
    for (uint32_t i = 0; i < num_pixels; i++) {
        int idx = i * channels;
        uint8_t r = src[idx];
        uint8_t g = src[idx + 1];
        uint8_t b = src[idx + 2];

        // Fixed-point arithmetic
        dst[i] = (77 * r + 150 * g + 29 * b) >> 8;
    }
}

void gray_to_rgb(uint8_t *dst, const uint8_t *src, int width, int height)
{
    uint32_t num_pixels = width * height;
    for (uint32_t i = 0; i < num_pixels; i++) {
        uint8_t gray = src[i];
        dst[i * 3 + 0] = gray;
        dst[i * 3 + 1] = gray;
        dst[i * 3 + 2] = gray;
    }
}

// ============================================================================
// PART A: Frame Differencing
// ============================================================================

/*
 * Compute absolute difference between two frames
 *
 * For each pixel: diff[i] = |frame1[i] - frame2[i]|
 *
 * This highlights areas that changed between frames
 */
void compute_difference(uint8_t *dst, const uint8_t *frame1, const uint8_t *frame2,
                       int width, int height)
{
    int num_pixels = width * height;

    for (int i = 0; i < num_pixels; i++) {
        // Absolute difference
        int diff = (int)frame1[i] - (int)frame2[i];
        if (diff < 0) diff = -diff;  // abs()

        dst[i] = (uint8_t)diff;
    }

    // Debug: Show difference statistics
    int min_diff = 255, max_diff = 0;
    long sum = 0;
    for (int i = 0; i < num_pixels; i++) {
        if (dst[i] < min_diff) min_diff = dst[i];
        if (dst[i] > max_diff) max_diff = dst[i];
        sum += dst[i];
    }
    printf("  Difference range: %d to %d, Mean: %.2f\n",
           min_diff, max_diff, (double)sum / num_pixels);
}

// ============================================================================
// PART B: Thresholding for Motion Detection
// ============================================================================

/*
 * Apply threshold to detect significant motion
 *
 * If difference > threshold → motion detected (white)
 * Else → no motion (black)
 */
void detect_motion(uint8_t *dst, const uint8_t *diff, int width, int height,
                  uint8_t threshold)
{
    int num_pixels = width * height;
    int motion_pixels = 0;

    for (int i = 0; i < num_pixels; i++) {
        if (diff[i] > threshold) {
            dst[i] = 255;  // Motion detected
            motion_pixels++;
        } else {
            dst[i] = 0;    // No motion
        }
    }

    double motion_percent = (double)motion_pixels / num_pixels * 100.0;
    printf("  Motion detected: %d pixels (%.2f%% of image)\n",
           motion_pixels, motion_percent);
}

// ============================================================================
// PART C: Simple Noise Reduction (Erosion)
// ============================================================================

/*
 * Erode binary image to remove small noise pixels
 *
 * A pixel stays white only if ALL its neighbors are white
 * This removes isolated white pixels (noise)
 */
void erode(uint8_t *dst, const uint8_t *src, int width, int height)
{
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            int idx = y * width + x;

            // Check 3x3 neighborhood
            int all_white = 1;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int neighbor_idx = (y + dy) * width + (x + dx);
                    if (src[neighbor_idx] != 255) {
                        all_white = 0;
                        break;
                    }
                }
                if (!all_white) break;
            }

            dst[idx] = all_white ? 255 : 0;
        }
    }

    // Copy edges
    for (int x = 0; x < width; x++) {
        dst[x] = 0;  // Top row
        dst[(height-1) * width + x] = 0;  // Bottom row
    }
    for (int y = 0; y < height; y++) {
        dst[y * width] = 0;  // Left column
        dst[y * width + (width-1)] = 0;  // Right column
    }
}

// ============================================================================
// PART D: Dilation (Fill Gaps)
// ============================================================================

/*
 * Dilate binary image to fill small gaps
 *
 * A pixel becomes white if ANY neighbor is white
 * This fills holes and connects nearby motion regions
 */
void dilate(uint8_t *dst, const uint8_t *src, int width, int height)
{
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            int idx = y * width + x;

            // Check 3x3 neighborhood
            int any_white = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int neighbor_idx = (y + dy) * width + (x + dx);
                    if (src[neighbor_idx] == 255) {
                        any_white = 1;
                        break;
                    }
                }
                if (any_white) break;
            }

            dst[idx] = any_white ? 255 : 0;
        }
    }

    // Copy edges
    for (int x = 0; x < width; x++) {
        dst[x] = src[x];
        dst[(height-1) * width + x] = src[(height-1) * width + x];
    }
    for (int y = 0; y < height; y++) {
        dst[y * width] = src[y * width];
        dst[y * width + (width-1)] = src[y * width + (width-1)];
    }
}

// ============================================================================
// Performance Measurement
// ============================================================================

double get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

// ============================================================================
// MAIN
// ============================================================================

int main(int argc, char *argv[])
{
    printf("=== Motion Detection Exercise ===\n\n");

    // Check arguments
    if (argc < 3) {
        printf("Usage: %s <image1.jpg> <image2.jpg> [threshold]\n", argv[0]);
        printf("Example: %s frame1.jpg frame2.jpg 30\n", argv[0]);
        printf("\nNote: To test, capture two frames with Pi camera:\n");
        printf("  1. Capture frame1.jpg\n");
        printf("  2. Move something in the scene\n");
        printf("  3. Capture frame2.jpg\n");
        printf("  4. Run: ./motion frame1.jpg frame2.jpg\n");
        return 1;
    }

    const char *file1 = argv[1];
    const char *file2 = argv[2];
    uint8_t threshold = (argc >= 4) ? atoi(argv[3]) : 30;

    printf("Motion threshold: %d\n\n", threshold);

    // Load both frames
    Image *frame1 = load_image(file1);
    if (!frame1) return 1;

    Image *frame2 = load_image(file2);
    if (!frame2) {
        free_image(frame1);
        return 1;
    }

    // Check dimensions match
    if (frame1->width != frame2->width || frame1->height != frame2->height) {
        printf("Error: Images must have same dimensions!\n");
        printf("  Frame 1: %dx%d\n", frame1->width, frame1->height);
        printf("  Frame 2: %dx%d\n", frame2->width, frame2->height);
        free_image(frame1);
        free_image(frame2);
        return 1;
    }

    int width = frame1->width;
    int height = frame1->height;

    // Convert to grayscale
    printf("\nConverting frames to grayscale...\n");
    uint8_t *gray1 = malloc(width * height);
    uint8_t *gray2 = malloc(width * height);
    rgb_to_gray(gray1, frame1->data, width, height, frame1->channels);
    rgb_to_gray(gray2, frame2->data, width, height, frame2->channels);

    // Allocate buffers
    uint8_t *difference = malloc(width * height);
    uint8_t *motion_mask = malloc(width * height);
    uint8_t *motion_clean = malloc(width * height);
    uint8_t *motion_filled = malloc(width * height);

    // Allocate output image
    Image *output = malloc(sizeof(Image));
    output->width = width;
    output->height = height;
    output->channels = 3;
    output->data = malloc(width * height * 3);

    printf("\n--- Part A: Compute Frame Difference ---\n");
    double start = get_time_ms();
    compute_difference(difference, gray1, gray2, width, height);
    printf("  Time: %.2f ms\n", get_time_ms() - start);

    // Save difference image
    gray_to_rgb(output->data, difference, width, height);
    save_image("output/difference.jpg", output);

    printf("\n--- Part B: Detect Motion ---\n");
    start = get_time_ms();
    detect_motion(motion_mask, difference, width, height, threshold);
    printf("  Time: %.2f ms\n", get_time_ms() - start);

    // Save motion mask
    gray_to_rgb(output->data, motion_mask, width, height);
    save_image("output/motion_raw.jpg", output);

    printf("\n--- Part C: Clean Up Noise (Morphology) ---\n");
    printf("Applying erosion (remove noise)...\n");
    erode(motion_clean, motion_mask, width, height);
    gray_to_rgb(output->data, motion_clean, width, height);
    save_image("output/motion_eroded.jpg", output);

    printf("Applying dilation (fill gaps)...\n");
    dilate(motion_filled, motion_clean, width, height);
    gray_to_rgb(output->data, motion_filled, width, height);
    save_image("output/motion_final.jpg", output);

    // Cleanup
    free(gray1);
    free(gray2);
    free(difference);
    free(motion_mask);
    free(motion_clean);
    free(motion_filled);
    free_image(frame1);
    free_image(frame2);
    free_image(output);

    printf("\n✓ Done!\n");
    printf("\nOutput images:\n");
    printf("  output/difference.jpg   - Raw pixel differences\n");
    printf("  output/motion_raw.jpg   - Binary motion mask (with noise)\n");
    printf("  output/motion_eroded.jpg - After noise removal\n");
    printf("  output/motion_final.jpg  - Final cleaned motion\n");
    printf("\nTry different thresholds: ./motion %s %s <threshold>\n", file1, file2);
    printf("  Low (10-20): Very sensitive, more noise\n");
    printf("  Medium (30-50): Balanced\n");
    printf("  High (60-100): Only large motion\n");

    return 0;
}

