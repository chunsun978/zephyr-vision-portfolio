# Motion Detection Exercise Makefile

CC = gcc
CFLAGS = -Wall -g -O0
CFLAGS_RELEASE = -Wall -O3 -march=native -mtune=native
LDFLAGS = -lm

SRC_DIR = src
OUT_DIR = output
TARGET = motion

# Create output directory
$(shell mkdir -p $(OUT_DIR))

all: $(TARGET)

$(TARGET): $(SRC_DIR)/motion.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)
	@echo "✓ Build complete (debug mode)!"
	@echo "Run: ./$(TARGET) <image1.jpg> <image2.jpg>"

release: $(SRC_DIR)/motion.c
	$(CC) $(CFLAGS_RELEASE) -o $(TARGET) $< $(LDFLAGS)
	@echo "✓ Build complete (optimized)!"
	@echo "Run: ./$(TARGET) <image1.jpg> <image2.jpg>"

run: $(TARGET)
	./$(TARGET) ../test_images/input.jpg ../test_images/input.jpg

clean:
	rm -f $(TARGET)
	rm -f $(OUT_DIR)/*.jpg
	@echo "✓ Cleaned"

.PHONY: all release run clean

