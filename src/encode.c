
#include "encode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

int encode(
    const char *bitmask,
    const char *src_path,
    const char *img_path,
    const char *out_path,
    size_t *len
) {

    *len = 0;

    size_t bitmask_len = strlen(bitmask);

    if (bitmask_len == 0)
        return 1;

    // Validate bitmask
    for (size_t i = 0; i < bitmask_len; i++) {
        if (bitmask[i] != '0' && bitmask[i] != '1')
            return 1;
    }

    // Open source file
    FILE *src = fopen(src_path, "rb");

    if (!src)
        return 1;

    // Determine source file size
    if (fseek(src, 0, SEEK_END) != 0) {
        fclose(src);
        return 1;
    }

    long file_size = ftell(src);

    if (file_size < 0 || fseek(src, 0, SEEK_SET) != 0) {
        fclose(src);
        return 1;
    }

    size_t src_size = (size_t)file_size;

    // Allocate memory for source file
    unsigned char *src_data = malloc(src_size ? src_size : 1);

    if (!src_data) {
        fclose(src);
        return 1;
    }

    // Read complete source file
    if (fread(src_data, 1, src_size, src) != src_size) {
        free(src_data);
        fclose(src);
        return 2;
    }

    fclose(src);

    // Load image
    int width, height, n;

    unsigned char *image = stbi_load(
        img_path, &width, &height, &n, 0
    );

    if (!image) {
        free(src_data);
        return 3;
    }

    // Calculate available image bytes
    size_t max_bytes =
        (size_t)width * (size_t)height * (size_t)n;

    // Calculate required image bits
    size_t bits_per_byte = 0;

    for (size_t i = 0; i < bitmask_len; i++) {
        if (bitmask[i] == '1')
            bits_per_byte++;
    }

    if (bits_per_byte == 0 ||
        src_size > max_bytes / 8 ||
        src_size * 8 > max_bytes * bits_per_byte) {
        free(src_data);
        stbi_image_free(image);
        return 4;
    }

    size_t bitmask_counter = 0;
    size_t written_bits = 0;
    size_t total_bits = src_size * 8;

    for (size_t i = 0; i < max_bytes && written_bits < total_bits; i++) {

        for (int j = 0; j < 8 && written_bits < total_bits; j++) {

            if (bitmask[bitmask_counter] == '1') {

                // Read source bit (MSB first)
                int bit = (src_data[written_bits / 8] >>
                           (7 - written_bits % 8)) & 1;

                // Image bit position (MSB first)
                unsigned char mask = (unsigned char)(1u << (7 - j));

                // Write bit into image
                image[i] = (image[i] & (unsigned char)~mask) |
                           (unsigned char)(bit ? mask : 0);

                written_bits++;
            }

            bitmask_counter++;

            if (bitmask_counter >= bitmask_len)
                bitmask_counter = 0;
        }
    }

    *len = written_bits;

    if (written_bits != total_bits) {
        free(src_data);
        stbi_image_free(image);
        return 4;
    }

    // Free source data
    free(src_data);

    // Write modified image
    int result = stbi_write_png(
        out_path,
        width,
        height,
        n,
        image,
        width * n
    );

    stbi_image_free(image);

    if (!result)
        return 5;

    return 0;
}
