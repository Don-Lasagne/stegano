#ifndef DECODE_H
#define DECODE_H

#include "stdio.h"
#include "stdlib.h"
#include <stb_image.h>

#define BYTE_ALIGNED(n) (bits/8 + (bits % 8 != 0))

int decode(char *bitmask, size_t bits, char *img_path, char *out_path);

#endif //DECODE_H
