/*
 * Exercise 1: Grayscale Conversion in Pure C
 *
 * Theory:
 * - Human eyes perceive green > red > blue
 * - Standard formula: Gray = 0.299*R + 0.587*G + 0.114*B
 * - We'll use INTEGER MATH ONLY for embedded efficiency
 *
 * Your Tasks:
 * 1. Load image using stb_image (provided)
 * 2. Implement rgb_to_gray() function
 * 3. Optimize using fixed-point arithmetic
 * 4. Measure performance
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>  // for getcwd()
#include <errno.h>   // for perror()

#define STB_IMAGE_IMPLEMENTATION
#include "../../lib/stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "../../lib/stb_image_write.h"

// ============================================================================
// PART A: Image Load/Save (Provided - just I/O)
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
    // Debug: Print current working directory and target path
    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("  Current directory: %s\n", cwd);
    printf("  Trying to save: %s\n", filename);

    int result = stbi_write_jpg(filename, img->width, img->height, img->channels, img->data, 90);
    if (result) {
        printf("✓ Saved: %s\n", filename);
    } else {
        printf("✗ Failed to save: %s\n", filename);
        perror("  Error");
    }
}

void free_image(Image *img) {
    if (img) {
        if (img->data) stbi_image_free(img->data);
        free(img);
    }
}

// ============================================================================
// PART B: YOUR CODE - Grayscale Conversion (Naive Version)
// ============================================================================

/*
 * TODO: Implement naive grayscale conversion
 *
 * Formula: Gray = 0.299*R + 0.587*G + 0.114*B
 *
 * 77/256 ≈ 0.299
 * 150/256 ≈ 0.587
 * 29/256 ≈ 0.114
 * Gray = (77*R + 150*G + 29*B) >> 8
 * >> 8 is the same as / 256
 * Hints:
 * - Input: src = RGB image data (R,G,B,R,G,B,...)
 * - Output: dst = Grayscale (G,G,G,...)
 * - Use floating point first, then optimize later
 *
 * Questions to answer in your code comments:
 * - Why weighted average instead of (R+G+B)/3?

 * - What's the color stride (how many bytes per pixel)?
 *   1 byte for R, 1 byte for G, 1 byte for B
 *   so 3 bytes per pixel
 *  for grayscale, we need to store the same value in all 3 channels
 *  so we can use the same index for all 3 channels
 *  dst[idx + 0] = gray;
 *  dst[idx + 1] = gray;
 *  dst[idx + 2] = gray;
 *
 */
void rgb_to_gray_naive(uint8_t *dst, const uint8_t *src, int width, int height, int channels)
{
    // TODO: Your implementation here
    // Loop through each pixel
    if (channels != 3) {
        printf("Error: Input image must have 3 channels\n");
        return;
    }

    if (dst == NULL || src == NULL) {
        printf("Error: Output or input image is NULL\n");
        return;
    }

    uint32_t num_pixels = width * height;

    for (uint32_t i = 0; i < num_pixels; i++) {
        int index = i * 3;

        uint8_t r = src[index + 0];
        uint8_t g = src[index + 1];
        uint8_t b = src[index + 2];
        uint8_t gray = (int)(0.299*r + 0.587*g + 0.114*b);

        dst[index + 0] = dst[index + 1] = dst[index + 2] = gray;
    }
}

// ============================================================================
// PART C: YOUR CODE - Optimized Version (Fixed-Point Math)
// ============================================================================

/*
 * TODO: Implement optimized version using INTEGER MATH ONLY
 *
 * Fixed-point trick:
 * - 0.299 ≈ 77/256   (multiply by 77, shift right 8)
 * - 0.587 ≈ 150/256  (multiply by 150, shift right 8)
 * - 0.114 ≈ 29/256   (multiply by 29, shift right 8)
 *
 * Formula: Gray = (77*R + 150*G + 29*B) >> 8
 *
 * Why is this faster?
 * - No floating point operations
 * - Bitshift is MUCH faster than division
 * - Works on any ARM processor (even without FPU)
 */
void rgb_to_gray_optimized(uint8_t *dst, const uint8_t *src, int width, int height, int channels)
{
    // TODO: Your implementation here
    // Same logic as naive but with integer math
    // Use >> 8 instead of / 256

    // TODO: Your implementation here
    // Loop through each pixel
    if (channels != 3) {
        printf("Error: Input image must have 3 channels\n");
        return;
    }

    if (dst == NULL || src == NULL) {
        printf("Error: Output or input image is NULL\n");
        return;
    }

    uint32_t num_pixels = width * height;

    for (uint32_t i = 0; i < num_pixels; i++) {
        int index = i * 3;

        uint8_t r = src[index + 0];
        uint8_t g = src[index + 1];
        uint8_t b = src[index + 2];
        uint8_t gray = (77*r + 150*g + 29*b) >> 8;

        dst[index + 0] = dst[index + 1] = dst[index + 2] = gray;
    }
}

// ============================================================================
// PART D: Performance Measurement
// ============================================================================

double get_time_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

void benchmark(const char *name, void (*func)(uint8_t*, const uint8_t*, int, int, int),
               uint8_t *dst, const uint8_t *src, int width, int height, int channels, int iterations)
{
    printf("\nBenchmarking: %s\n", name);

    double start = get_time_ms();
    for (int i = 0; i < iterations; i++) {
        func(dst, src, width, height, channels);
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
    printf("=== Grayscale Conversion Exercise ===\n\n");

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

    // Allocate output image (grayscale - still 3 channels for JPG)
    Image *output = malloc(sizeof(Image));
    output->width = input->width;
    output->height = input->height;
    output->channels = 3;  // Keep 3 channels for JPG output
    output->data = malloc(output->width * output->height * output->channels);

    // TODO: Call your functions here
    printf("\n--- Part B: Naive Implementation ---\n");
    rgb_to_gray_naive(output->data, input->data, input->width, input->height, input->channels);
    save_image("output/grayscale_naive.jpg", output);

    printf("\n--- Part C: Optimized Implementation ---\n");
    rgb_to_gray_optimized(output->data, input->data, input->width, input->height, input->channels);
    save_image("output/grayscale_optimized.jpg", output);

    printf("\n--- Part D: Performance Comparison ---\n");
    benchmark("Naive", rgb_to_gray_naive, output->data, input->data,
               input->width, input->height, input->channels, 100);
    benchmark("Optimized", rgb_to_gray_optimized, output->data, input->data,
               input->width, input->height, input->channels, 100);

    // Cleanup
    free_image(input);
    free_image(output);

    printf("\n✓ Done!\n");
    return 0;
}

