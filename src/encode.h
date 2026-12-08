//
// Created by Don Lasgne on 22.09.25.
//

#ifndef STEGANOGRAPHY_CONFIG_ENCODE_H
#define STEGANOGRAPHY_CONFIG_ENCODE_H

#include <stb_image.h>
#include <stb_image_write.h>

int encode(const char *bitmask, const char *src_path, const char *img_path, const char *out_path, size_t *len);

#endif //STEGANOGRAPHY_CONFIG_ENCODE_H