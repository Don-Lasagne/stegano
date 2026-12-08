#include "cli.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>

#define DEFAULT_BITMASK "00000011"

void cli_print_help(void) {
    printf(
        "Usage:\n"
        "   stegano <mode> [options] [...]\n"
        "   stegano {-h --help}\n"
        "\n"
        "Modes:\n"
        "   encode [options] <src> <img> <out>\n"
        "   decode [options] <-l bits> <src> <out>\n"
        "\n"
        "Options:\n"
        "   -b      Bitmask for encoding/decoding.\n"
        "           Default: 00000011\n"
        "   -l      Number of bits to decode.\n"
    );
}

static int validate_bitmask(const char *mask) {
    if (mask == NULL || strlen(mask) != 8)
        return -1;

    if (strspn(mask, "01") != 8)
        return -1;

    return 0;
}

static int parse_bits(const char *str, unsigned int *bits) {
    char *end;
    unsigned long value;

    errno = 0;
    value = strtoul(str, &end, 10);

    if (errno != 0 ||
        str == end ||
        *end != '\0' ||
        value == 0 ||
        value > UINT_MAX) {
        return -1;
    }

    *bits = (unsigned int) value;
    return 0;
}

int cli_parse(int argc, char **argv, CliArgs *args) {
    if (args == NULL || argv == NULL)
        return -1;

    *args = (CliArgs){
        .mode = MODE_NONE,
        .src = NULL,
        .img = NULL,
        .out = NULL,
        .bitmask = DEFAULT_BITMASK,
        .bits = 0,
        .help = false
    };

    if (argc < 2)
        return -1;

    if (strcmp(argv[1], "-h") == 0 ||
        strcmp(argv[1], "--help") == 0) {
        args->help = true;
        return 0;
    }

    if (strcmp(argv[1], "encode") == 0) {
        args->mode = MODE_ENCODE;
    } else if (strcmp(argv[1], "decode") == 0) {
        args->mode = MODE_DECODE;
    } else {
        fprintf(stderr, "Error: Unknown mode '%s'\n", argv[1]);
        return -1;
    }

    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0) {
            args->help = true;
            return 0;
        }
    }

    optind = 2;
    opterr = 0;

    int opt;

    while ((opt = getopt(argc, argv, ":b:l:h")) != -1) {
        switch (opt) {
            case 'b':
                if (validate_bitmask(optarg) != 0) {
                    fprintf(stderr, "Error: Invalid bitmask\n");
                    return -1;
                }

                args->bitmask = optarg;
                break;

            case 'l':
                if (args->mode != MODE_DECODE) {
                    fprintf(stderr, "Error: -l is only valid for decode\n");
                    return -1;
                }

                if (parse_bits(optarg, &args->bits) != 0) {
                    fprintf(stderr, "Error: Invalid bit count\n");
                    return -1;
                }

                break;

            case 'h':
                args->help = true;
                return 0;

            case ':':
                fprintf(stderr, "Error: Option -%c requires an argument\n",
                        optopt);
                return -1;

            case '?':
            default:
                fprintf(stderr, "Error: Unknown option -%c\n", optopt);
                return -1;
        }
    }

    int remaining = argc - optind;

    if (args->mode == MODE_ENCODE) {
        if (remaining != 3) {
            fprintf(stderr,
                    "Error: encode requires <src> <img> <out>\n");
            return -1;
        }

        args->src = argv[optind];
        args->img = argv[optind + 1];
        args->out = argv[optind + 2];
    } else if (args->mode == MODE_DECODE) {
        if (remaining != 2 || args->bits == 0) {
            fprintf(stderr,
                    "Error: decode requires -l <bits> <src> <out>\n");
            return -1;
        }

        args->img = argv[optind];
        args->out = argv[optind + 1];
    }

    return 0;
}

int cli_validate_files(CliArgs *args) {
    if (access(args->img, F_OK) != 0) {
        fprintf(stderr, "Error: image does not exist\n");
        return 1;
    }
    if (args->mode == MODE_ENCODE && access(args->src, F_OK) != 0) {
        fprintf(stderr, "Error: src-file does not exist\n");
        return 1;
    }
    if (access(args->out, F_OK) == 0) {
        char buf[2];
        printf("out-file already exist. Override (Y/n)? \n");
        fgets(buf, sizeof(buf), stdin);
        if (buf[0] != 'y' && buf[0] != 'Y' && buf[0] != '\n') {
            printf("Not overriding, exiting\n");
            return 1;
        }
    }
    return 0;
}
