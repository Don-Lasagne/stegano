#include <stdio.h>
#include "cli.h"
#include "decode.h"
#include "encode.h"

int main(int argc, char **argv) {
    CliArgs args;

    if (cli_parse(argc, argv, &args) != 0) {
        cli_print_help();
        return 1;
    }

    if (args.help) {
        cli_print_help();
        return 0;
    }

    if (cli_validate_files(&args)) {
        return 0;
    }
    switch (args.mode) {
        case MODE_ENCODE:
            printf("Encoding:\n");
            printf("Source: %s\n", args.src);
            printf("Image:  %s\n", args.img);
            printf("Output: %s\n", args.out);
            printf("Mask:   %s\n", args.bitmask);

            size_t encoded_bits = 0;

            int result = encode(
                args.bitmask,
                args.src,
                args.img,
                args.out,
                &encoded_bits
            );

            if (result != 0) {
                fprintf(stderr, "Encoding failed (error %d)\n", result);
                return 1;
            }

            printf("Successfully encoded %zu bits.\n", encoded_bits);

            break;

        case MODE_DECODE:
            printf("Decoding:\n");
            printf("Source: %s\n", args.src);
            printf("Output: %s\n", args.out);
            printf("Mask:   %s\n", args.bitmask);
            printf("Bits:   %u\n", args.bits);

            result = decode(
                args.bitmask,
                args.bits,
                args.img,
                args.out
            );

            if (result != 1) {
                fprintf(stderr, "Decoding failed (error %u)\n", result);
                return 1;
            }

            printf("Successfully decoded %zu bits.\n",
                   (size_t)args.bits);
            break;

        default:
            return 1;
    }

    return 0;
}
