/*
 * Exercise 3: Sobel Edge Detection in Pure C
 *
 * Theory:
 * - Edges = rapid changes in brightness (high gradients)
 * - Sobel operator computes gradient in X and Y directions
 * - Magnitude = sqrt(Gx² + Gy²) shows edge strength
 * - Threshold converts to binary edges
 *
 * Your Tasks:
 * 1. Compute Sobel gradients (Gx and Gy)
 * 2. Calculate gradient magnitude
 * 3. Apply thresholding for binary edges
 * 4. Optimize with fast approximations
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>
#include <math.h>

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

    printf("✓ Loaded: %dx%d, %d channels\n", img->width, img->height, img->channels);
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
// Sobel Kernels (Same as Exercise 2)
// ============================================================================

const int8_t sobel_x[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
};

const int8_t sobel_y[3][3] = {
    {-1, -2, -1},
    { 0,  0,  0},
    { 1,  2,  1}
};

// ============================================================================
// Helper: RGB to Grayscale (From Exercise 1)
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
// Helper: 3x3 Convolution (From Exercise 2)
// ============================================================================

void convolve_3x3(int16_t *dst, const uint8_t *src, int width, int height,
                  const int8_t kernel[3][3])
{
    // Note: Output is int16_t because Sobel can produce negative values!
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int sum = 0;

            // Apply 3x3 kernel
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int ny = y + ky;
                    int nx = x + kx;

                    // Zero padding
                    if (ny >= 0 && ny < height && nx >= 0 && nx < width) {
                        int pixel_value = src[ny * width + nx];
                        int kernel_value = kernel[ky + 1][kx + 1];
                        sum += pixel_value * kernel_value;
                    }
                }
            }

            // Store as signed 16-bit (can be negative!)
            dst[y * width + x] = (int16_t)sum;
        }
    }
}

// ============================================================================
// PART A: YOUR CODE - Gradient Magnitude (Exact)
// ============================================================================

/*
 * TODO: Compute gradient magnitude using exact formula
 *
 * Formula: magnitude = sqrt(Gx² + Gy²)
 *
 * Parameters:
 * - dst: output magnitude (uint8_t, 0-255)
 * - gx: gradient in X direction (int16_t, can be negative)
 * - gy: gradient in Y direction (int16_t, can be negative)
 * - width, height: image dimensions
 *
 * Steps:
 * 1. For each pixel, compute Gx² + Gy²
 * 2. Take square root
 * 3. Clamp to 0-255 range
 * 4. Store as uint8_t
 *
 * Questions to answer in comments:
 * - Why do we square the gradients?
 * - What happens if we don't take square root?
 * - How expensive is sqrt() operation?
 */
void compute_magnitude_exact(uint8_t *dst, const int16_t *gx, const int16_t *gy,
                             int width, int height)
{
    for (int i = 0; i < width * height; i++) {
        // Compute gradient magnitude: sqrt(Gx² + Gy²)
        double magnitude = sqrt((double)(gx[i] * gx[i] + gy[i] * gy[i]));

        // Clamp to 0-255 range BEFORE writing
        if (magnitude < 0) magnitude = 0;
        if (magnitude > 255) magnitude = 255;

        // Now write the clamped value
        dst[i] = (uint8_t)magnitude;
    }
}

// ============================================================================
// PART B: YOUR CODE - Gradient Magnitude (Fast Approximation)
// ============================================================================

/*
 * TODO: Compute gradient magnitude using fast approximation
 *
 * Fast approximation: magnitude ≈ |Gx| + |Gy|
 *
 * Why this works:
 * - For 45° angle: |Gx| = |Gy|, so |Gx| + |Gy| = 2*|G|, but √(G² + G²) = √2*|G| ≈ 1.41*|G|
 * - Error is ~30-40%, but MUCH faster (no multiply, no sqrt!)
 * - Good enough for many embedded applications
 *
 * Even better approximation:
 * magnitude ≈ max(|Gx|, |Gy|) + 0.5 * min(|Gx|, |Gy|)
 * - More accurate, still fast
 *
 * Start with simple |Gx| + |Gy|, then try the better version!
 */
void compute_magnitude_fast(uint8_t *dst, const int16_t *gx, const int16_t *gy,
                            int width, int height)
{
    // Fast approximation: magnitude ≈ |Gx| + |Gy|
    // Much faster than sqrt, good enough for embedded systems!

    for (int i = 0; i < width * height; i++) {
        // Use absolute values (always positive, so no need to check < 0)
        int magnitude = abs(gx[i]) + abs(gy[i]);

        // Clamp to 0-255 range BEFORE writing
        // Note: magnitude is always >= 0 due to abs(), so only check upper bound
        if (magnitude > 255) magnitude = 255;

        // Write the clamped value
        dst[i] = (uint8_t)magnitude;
    }
}

// ============================================================================
// PART C: YOUR CODE - Thresholding
// ============================================================================

/*
 * TODO: Apply threshold to create binary edge map
 *
 * Simple thresholding:
 * - If magnitude > threshold → white (255)
 * - If magnitude <= threshold → black (0)
 *
 * Parameters:
 * - dst: output binary image (uint8_t, 0 or 255)
 * - src: input magnitude image (uint8_t, 0-255)
 * - width, height: image dimensions
 * - threshold: cutoff value (typically 20-100)
 *
 * Questions to answer:
 * - How do you choose the threshold?
 * - What happens with too low threshold?
 * - What happens with too high threshold?
 */
void apply_threshold(uint8_t *dst, const uint8_t *src, int width, int height,
                    uint8_t threshold)
{
    // TODO: Your implementation here

    // Hint: Simple loop with if-else
    // dst[i] = (src[i] > threshold) ? 255 : 0;
    for (int i = 0; i < width * height; i++) {
        if (src[i] > threshold) {
            dst[i] = 255;
        } else {
            dst[i] = 0;
        }
    }
}

// ============================================================================
// BONUS: Otsu's Method (Automatic Threshold Selection)
// ============================================================================

/*
 * BONUS: Implement Otsu's method for automatic threshold selection
 *
 * Otsu's method finds optimal threshold by:
 * 1. Computing histogram of image
 * 2. Trying all possible thresholds (0-255)
 * 3. Selecting threshold that maximizes inter-class variance
 *
 * This is advanced! Try it if you finish early.
 */
uint8_t otsu_threshold(const uint8_t *img, int width, int height)
{
    // BONUS: Your implementation here (optional!)
    // This is just a placeholder - returns default threshold
    return 50;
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
    printf("=== Sobel Edge Detection Exercise ===\n\n");

    // Check arguments
    if (argc < 2) {
        printf("Usage: %s <input_image> [threshold]\n", argv[0]);
        printf("Example: %s ../../test_images/input.jpg 50\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];
    uint8_t threshold = (argc >= 3) ? atoi(argv[2]) : 50;

    printf("Using threshold: %d\n\n", threshold);

    // Load input image
    Image *input = load_image(input_file);
    if (!input) return 1;

    // Convert to grayscale
    printf("Converting to grayscale...\n");
    uint8_t *gray = malloc(input->width * input->height);
    rgb_to_gray(gray, input->data, input->width, input->height, input->channels);

    // Allocate buffers for gradients (int16_t for signed values!)
    int16_t *gradient_x = malloc(input->width * input->height * sizeof(int16_t));
    int16_t *gradient_y = malloc(input->width * input->height * sizeof(int16_t));
    uint8_t *magnitude_exact = malloc(input->width * input->height);
    uint8_t *magnitude_fast = malloc(input->width * input->height);
    uint8_t *edges_exact = malloc(input->width * input->height);
    uint8_t *edges_fast = malloc(input->width * input->height);

    // Allocate output image
    Image *output = malloc(sizeof(Image));
    output->width = input->width;
    output->height = input->height;
    output->channels = 3;
    output->data = malloc(output->width * output->height * 3);

    printf("\n--- Part A: Compute Sobel Gradients ---\n");

    // Compute Sobel X and Y gradients
    printf("Computing Sobel X gradient...\n");
    convolve_3x3(gradient_x, gray, input->width, input->height, sobel_x);

    // Debug: Check gradient values
    int16_t min_gx = 32767, max_gx = -32768;
    for (int i = 0; i < input->width * input->height; i++) {
        if (gradient_x[i] < min_gx) min_gx = gradient_x[i];
        if (gradient_x[i] > max_gx) max_gx = gradient_x[i];
    }
    printf("  Gx range: %d to %d\n", min_gx, max_gx);

    printf("Computing Sobel Y gradient...\n");
    convolve_3x3(gradient_y, gray, input->width, input->height, sobel_y);

    // Debug: Check gradient values
    int16_t min_gy = 32767, max_gy = -32768;
    for (int i = 0; i < input->width * input->height; i++) {
        if (gradient_y[i] < min_gy) min_gy = gradient_y[i];
        if (gradient_y[i] > max_gy) max_gy = gradient_y[i];
    }
    printf("  Gy range: %d to %d\n", min_gy, max_gy);

    printf("\n--- Part B: Compute Gradient Magnitude ---\n");

    // TODO: Uncomment when you implement the functions

    // Exact magnitude
    printf("Computing exact magnitude (sqrt method)...\n");
    double start_exact = get_time_ms();
    compute_magnitude_exact(magnitude_exact, gradient_x, gradient_y, input->width, input->height);
    double time_exact = get_time_ms() - start_exact;
    printf("  Time: %.2f ms\n", time_exact);

    // Debug: Check magnitude values
    uint8_t min_mag = 255, max_mag = 0;
    for (int i = 0; i < input->width * input->height; i++) {
        if (magnitude_exact[i] < min_mag) min_mag = magnitude_exact[i];
        if (magnitude_exact[i] > max_mag) max_mag = magnitude_exact[i];
    }
    printf("  Magnitude range: %d to %d\n", min_mag, max_mag);

    // Fast approximation
    printf("Computing fast magnitude (approximation)...\n");
    double start_fast = get_time_ms();
    compute_magnitude_fast(magnitude_fast, gradient_x, gradient_y, input->width, input->height);
    double time_fast = get_time_ms() - start_fast;
    printf("  Time: %.2f ms (%.1fx faster than exact)\n", time_fast, time_exact / time_fast);

    printf("\n--- Part C: Apply Thresholding ---\n");

    // TODO: Uncomment when you implement the function

    //Apply threshold to get binary edges
    printf("Applying threshold to exact magnitude...\n");
    apply_threshold(edges_exact, magnitude_exact, input->width, input->height, threshold);
    gray_to_rgb(output->data, edges_exact, input->width, input->height);
    save_image("output/edges_exact.jpg", output);

    printf("Applying threshold to fast magnitude...\n");
    apply_threshold(edges_fast, magnitude_fast, input->width, input->height, threshold);
    gray_to_rgb(output->data, edges_fast, input->width, input->height);
    save_image("output/edges_fast.jpg", output);

    // Save magnitude images (before thresholding) for visualization
    printf("\nSaving magnitude images...\n");
    gray_to_rgb(output->data, magnitude_exact, input->width, input->height);
    save_image("output/magnitude_exact.jpg", output);

    gray_to_rgb(output->data, magnitude_fast, input->width, input->height);
    save_image("output/magnitude_fast.jpg", output);

    // Cleanup
    free(gray);
    free(gradient_x);
    free(gradient_y);
    free(magnitude_exact);
    free(magnitude_fast);
    free(edges_exact);
    free(edges_fast);
    free_image(input);
    free_image(output);

    printf("\n✓ Done!\n");
    printf("\nTry different thresholds: ./edges %s <threshold>\n", input_file);
    printf("  Low threshold (20-30): More edges, more noise\n");
    printf("  Medium threshold (50-70): Balanced\n");
    printf("  High threshold (100-150): Only strong edges\n");

    return 0;
}

