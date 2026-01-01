/*
 * Exercise 2: 2D Convolution in Pure C
 *
 * Theory:
 * - Convolution = sliding window that multiplies kernel with image patch
 * - Used for: blur, sharpen, edge detection, and many more operations
 * - Formula: output[x,y] = sum of (image[x+i, y+j] * kernel[i,j])
 *
 * Your Tasks:
 * 1. Implement basic 3x3 convolution
 * 2. Handle edge cases (padding, mirror, clamp)
 * 3. Test with different kernels (blur, sharpen, edges)
 * 4. Optimize for performance
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <errno.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../../lib/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../../lib/stb_image_write.h"

// ============================================================================
// Image Structure and I/O (Same as Exercise 1)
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
// Kernel Definitions
// ============================================================================

// Blur kernel (Gaussian-like)
const int8_t kernel_blur[3][3] = {
    {1, 2, 1},
    {2, 4, 2},
    {1, 2, 1}
};
const int divisor_blur = 16;

// Sharpen kernel
const int8_t kernel_sharpen[3][3] = {
    { 0, -1,  0},
    {-1,  5, -1},
    { 0, -1,  0}
};
const int divisor_sharpen = 1;

// Edge detection (Sobel X)
const int8_t kernel_edge_x[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
};
const int divisor_edge = 1;

// Edge detection (Sobel Y)
const int8_t kernel_edge_y[3][3] = {
    {-1, -2, -1},
    { 0,  0,  0},
    { 1,  2,  1}
};

// Identity (no change - for testing)
const int8_t kernel_identity[3][3] = {
    {0, 0, 0},
    {0, 1, 0},
    {0, 0, 0}
};
const int divisor_identity = 1;

// ============================================================================
// PART A: YOUR CODE - Basic 3x3 Convolution
// ============================================================================

/*
 * TODO: Implement 3x3 convolution
 *
 * Parameters:
 * - dst: output image buffer (grayscale, 1 channel)
 * - src: input image buffer (grayscale, 1 channel)
 * - width, height: image dimensions
 * - kernel: 3x3 convolution kernel
 * - divisor: normalization factor (divide result by this)
 *
 * Edge Handling Options:
 * 1. Zero padding - assume 0 outside image (simplest)
 * 2. Mirror/reflect - mirror pixels at edges
 * 3. Clamp - use edge pixel values
 * 4. Skip edges - output smaller image (not recommended)
 *
 * Start with zero padding (simplest), then try others!
 *
 * Algorithm:
 * For each pixel (x, y) in the image:
 *   sum = 0
 *   For each kernel position (i, j) from -1 to 1:
 *     sum += image[x+i, y+j] * kernel[i+1, j+1]
 *   output[x, y] = sum / divisor
 *
 * Questions to answer in comments:
 * - Why do we need a divisor?
 * - What happens without normalization?
 * - How do you handle edges?
 */
void convolve_3x3(uint8_t *dst, const uint8_t *src, int width, int height,
                  const int8_t kernel[3][3], int divisor)
{
    // TODO: Your implementation here

    // Hints:
    // 1. Loop through each pixel (but be careful at edges!)
    // 2. For each pixel, loop through 3x3 neighborhood
    // 3. Multiply neighborhood pixels by kernel values
    // 4. Sum the results
    // 5. Divide by divisor and clamp to 0-255
    // 6. Handle edges (zero padding is simplest)

    // Example edge handling (zero padding):
    // if (x+i < 0 || x+i >= width || y+j < 0 || y+j >= height)
    //     pixel_value = 0;  // Assume 0 outside image

    uint32_t num_pixels = width * height;

    if (dst == NULL || src == NULL) {
        printf("Error: Output or input image is NULL\n");
        return;
    }

    if (width < 3 || height < 3) {
        printf("Error: Image width or height is less than 3\n");
        return;
    }

    // Loop through each pixel
    for (uint32_t i = 0; i < height; i++) {
        for (uint32_t j = 0; j < width; j++) {
            int sum = 0;

            // Apply 3x3 kernel to this pixel
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    // Calculate neighbor coordinates
                    int ni = (int)i + ky;  // Neighbor row
                    int nj = (int)j + kx;  // Neighbor column

                    int kernel_value = kernel[ky+1][kx+1];

                    // Zero padding: check if neighbor is inside image
                    int pixel_value;
                    if (ni >= 0 && ni < (int)height && nj >= 0 && nj < (int)width) {
                        // Inside image - use actual pixel
                        pixel_value = src[ni * width + nj];
                    } else {
                        // Outside image - use 0 (zero padding)
                        pixel_value = 0;
                    }

                    sum += pixel_value * kernel_value;
                }
            }

            // Normalize by divisor
            sum = sum / divisor;

            // Clamp to valid range [0, 255]
            if (sum < 0) sum = 0;
            if (sum > 255) sum = 255;

            // Write output
            dst[i * width + j] = (uint8_t)sum;
        }
    }
}

// ============================================================================
// PART B: YOUR CODE - Optimized Version
// ============================================================================

/*
 * TODO: Implement optimized convolution
 *
 * Optimization ideas:
 * 1. Use pointer arithmetic instead of array indexing
 * 2. Unroll inner loops (3x3 is small enough)
 * 3. Minimize bounds checking
 * 4. Process interior pixels separately from edges
 * 5. Use SIMD if you're ambitious!
 *
 * Strategy:
 * - Process interior pixels (no bounds checking needed)
 * - Process edge pixels separately (with bounds checking)
 * This can be 2-3x faster!
 */
void convolve_3x3_optimized(uint8_t *dst, const uint8_t *src, int width, int height,
                            const int8_t kernel[3][3], int divisor)
{
    // Optimized version: separate fast path (interior) from slow path (edges)

    // Fast path: Process interior pixels (no bounds checking needed!)
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            // Pointer to top-left of 3x3 neighborhood
            const uint8_t *p = &src[(y - 1) * width + (x - 1)];
            int sum = 0;

            // Unrolled 3x3 convolution (no bounds checking!)
            // Row -1
            sum += p[0] * kernel[0][0];
            sum += p[1] * kernel[0][1];
            sum += p[2] * kernel[0][2];

            // Row 0
            p += width;
            sum += p[0] * kernel[1][0];
            sum += p[1] * kernel[1][1];
            sum += p[2] * kernel[1][2];

            // Row +1
            p += width;
            sum += p[0] * kernel[2][0];
            sum += p[1] * kernel[2][1];
            sum += p[2] * kernel[2][2];

            // Normalize and clamp
            sum /= divisor;
            if (sum < 0) sum = 0;
            if (sum > 255) sum = 255;

            dst[y * width + x] = (uint8_t)sum;
        }
    }

    // Slow path: Handle edge pixels (with bounds checking, reuse basic function logic)
    // Top row
    for (int x = 0; x < width; x++) {
        int sum = 0;
        for (int ky = -1; ky <= 1; ky++) {
            for (int kx = -1; kx <= 1; kx++) {
                int ny = 0 + ky;
                int nx = x + kx;
                if (ny >= 0 && ny < height && nx >= 0 && nx < width) {
                    sum += src[ny * width + nx] * kernel[ky + 1][kx + 1];
                }
            }
        }
        sum /= divisor;
        if (sum < 0) sum = 0;
        if (sum > 255) sum = 255;
        dst[x] = (uint8_t)sum;
    }

    // Bottom row
    for (int x = 0; x < width; x++) {
        int sum = 0;
        for (int ky = -1; ky <= 1; ky++) {
            for (int kx = -1; kx <= 1; kx++) {
                int ny = (height - 1) + ky;
                int nx = x + kx;
                if (ny >= 0 && ny < height && nx >= 0 && nx < width) {
                    sum += src[ny * width + nx] * kernel[ky + 1][kx + 1];
                }
            }
        }
        sum /= divisor;
        if (sum < 0) sum = 0;
        if (sum > 255) sum = 255;
        dst[(height - 1) * width + x] = (uint8_t)sum;
    }

    // Left column (excluding corners)
    for (int y = 1; y < height - 1; y++) {
        int sum = 0;
        for (int ky = -1; ky <= 1; ky++) {
            for (int kx = -1; kx <= 1; kx++) {
                int ny = y + ky;
                int nx = 0 + kx;
                if (ny >= 0 && ny < height && nx >= 0 && nx < width) {
                    sum += src[ny * width + nx] * kernel[ky + 1][kx + 1];
                }
            }
        }
        sum /= divisor;
        if (sum < 0) sum = 0;
        if (sum > 255) sum = 255;
        dst[y * width] = (uint8_t)sum;
    }

    // Right column (excluding corners)
    for (int y = 1; y < height - 1; y++) {
        int sum = 0;
        for (int ky = -1; ky <= 1; ky++) {
            for (int kx = -1; kx <= 1; kx++) {
                int ny = y + ky;
                int nx = (width - 1) + kx;
                if (ny >= 0 && ny < height && nx >= 0 && nx < width) {
                    sum += src[ny * width + nx] * kernel[ky + 1][kx + 1];
                }
            }
        }
        sum /= divisor;
        if (sum < 0) sum = 0;
        if (sum > 255) sum = 255;
        dst[y * width + (width - 1)] = (uint8_t)sum;
    }
}

// ============================================================================
// Helper Functions
// ============================================================================

// Convert color image to grayscale (reuse from Exercise 1!)
void rgb_to_gray(uint8_t *dst, const uint8_t *src, int width, int height, int channels)
{
    uint32_t num_pixels = width * height;
    for (uint32_t i = 0; i < num_pixels; i++) {
        int idx = i * channels;
        uint8_t r = src[idx];
        uint8_t g = src[idx + 1];
        uint8_t b = src[idx + 2];

        // Fixed-point arithmetic (from Exercise 1)
        dst[i] = (77 * r + 150 * g + 29 * b) >> 8;
    }
}

// Convert grayscale back to RGB for saving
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
// Performance Measurement
// ============================================================================

double get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

void benchmark_convolution(const char *name,
                          void (*func)(uint8_t*, const uint8_t*, int, int, const int8_t[3][3], int),
                          uint8_t *dst, const uint8_t *src, int width, int height,
                          const int8_t kernel[3][3], int divisor, int iterations)
{
    printf("\nBenchmarking: %s\n", name);

    double start = get_time_ms();
    for (int i = 0; i < iterations; i++) {
        func(dst, src, width, height, kernel, divisor);
    }
    double end = get_time_ms();

    double avg_time = (end - start) / iterations;
    double fps = 1000.0 / avg_time;

    printf("  Average time: %.2f ms\n", avg_time);
    printf("  Throughput: %.1f FPS\n", fps);
    printf("  Pixels/sec: %.1f MP/s\n", (width * height * fps) / 1000000.0);
}

// ============================================================================
// MAIN
// ============================================================================

int main(int argc, char *argv[])
{
    printf("=== 2D Convolution Exercise ===\n\n");

    // Check arguments
    if (argc < 2) {
        printf("Usage: %s <input_image>\n", argv[0]);
        printf("Example: %s ../../test_images/input.jpg\n", argv[0]);
        return 1;
    }

    const char *input_file = argv[1];

    // Load input image
    Image *input = load_image(input_file);
    if (!input) return 1;

    // Convert to grayscale (convolution works on single channel)
    printf("\nConverting to grayscale...\n");
    uint8_t *gray = malloc(input->width * input->height);
    rgb_to_gray(gray, input->data, input->width, input->height, input->channels);

    // Allocate output buffers
    uint8_t *output_gray = malloc(input->width * input->height);
    Image *output = malloc(sizeof(Image));
    output->width = input->width;
    output->height = input->height;
    output->channels = 3;
    output->data = malloc(output->width * output->height * 3);

    printf("\n--- Part A: Test Different Kernels ---\n");

    // TODO: Uncomment these as you implement the functions

    // Test blur
    printf("\nApplying blur kernel...\n");
    convolve_3x3(output_gray, gray, input->width, input->height, kernel_blur, divisor_blur);
    gray_to_rgb(output->data, output_gray, input->width, input->height);
    save_image("output/blur.jpg", output);

    // Test sharpen
    printf("\nApplying sharpen kernel...\n");
    convolve_3x3(output_gray, gray, input->width, input->height, kernel_sharpen, divisor_sharpen);
    gray_to_rgb(output->data, output_gray, input->width, input->height);
    save_image("output/sharpen.jpg", output);

    // Test edge detection (Sobel X)
    printf("\nApplying edge detection (Sobel X)...\n");
    convolve_3x3(output_gray, gray, input->width, input->height, kernel_edge_x, divisor_edge);
    gray_to_rgb(output->data, output_gray, input->width, input->height);
    save_image("output/edges_x.jpg", output);

    // Test edge detection (Sobel Y)
    printf("\nApplying edge detection (Sobel Y)...\n");
    convolve_3x3(output_gray, gray, input->width, input->height, kernel_edge_y, divisor_edge);
    gray_to_rgb(output->data, output_gray, input->width, input->height);
    save_image("output/edges_y.jpg", output);

    printf("\n--- Part B: Performance Comparison ---\n");

    // TODO: Uncomment when you've implemented both versions
    benchmark_convolution("Basic", convolve_3x3, output_gray, gray,
                         input->width, input->height, kernel_blur, divisor_blur, 10);
    benchmark_convolution("Optimized", convolve_3x3_optimized, output_gray, gray,
                          input->width, input->height, kernel_blur, divisor_blur, 10);

    // Cleanup
    free(gray);
    free(output_gray);
    free_image(input);
    free_image(output);

    printf("\n✓ Done!\n");
    return 0;
}

