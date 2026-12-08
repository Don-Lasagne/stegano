
#include "decode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int decode(
    char *bitmask,
    size_t bits,
    char *img_path,
    char *out_path
) {
    if (!bitmask || !img_path || !out_path)
        return 0;

    size_t bitmask_len = strlen(bitmask);

    if (bitmask_len == 0)
        return 0;

    for (size_t i = 0; i < bitmask_len; i++) {
        if (bitmask[i] != '0' && bitmask[i] != '1')
            return 0;
    }

    size_t output_size = bits / 8 + (bits % 8 != 0);

    unsigned char *out = calloc(output_size ? output_size : 1, 1);

    if (!out)
        return 0;

    int width, height, n;

    unsigned char *data = stbi_load(
        img_path, &width, &height, &n, 0
    );

    if (!data) {
        free(out);
        return 0;
    }

    size_t image_size =
        (size_t)width * (size_t)height * (size_t)n;

    size_t bitmask_counter = 0;
    size_t read_count = 0;

    for (size_t i = 0; i < image_size && read_count < bits; i++) {

        for (int j = 0; j < 8 && read_count < bits; j++) {

            if (bitmask[bitmask_counter] == '1') {

                int bit = (data[i] >> (7 - j)) & 1;

                out[read_count / 8] |=
                    (unsigned char)(bit << (7 - read_count % 8));

                read_count++;
            }

            bitmask_counter++;

            if (bitmask_counter >= bitmask_len)
                bitmask_counter = 0;
        }
    }

    stbi_image_free(data);

    // Check whether enough bits were decoded
    if (read_count != bits) {
        free(out);
        return 0;
    }

    // Write output file
    FILE *file = fopen(out_path, "wb");

    if (!file) {
        free(out);
        return 0;
    }

    size_t written = fwrite(out, 1, output_size, file);

    int close_result = fclose(file);

    free(out);

    if (written != output_size || close_result != 0)
        return 0;

    return 1;
}