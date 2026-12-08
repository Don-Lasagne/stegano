
#ifndef CLI_H
#define CLI_H

#include <stdbool.h>

typedef enum {
    MODE_NONE,
    MODE_ENCODE,
    MODE_DECODE
} CliMode;

typedef struct {
    CliMode mode;

    char *src;
    char *img;
    char *out;

    char *bitmask;
    unsigned int bits;

    bool help;
} CliArgs;

int cli_parse(int argc, char **argv, CliArgs *args);

void cli_print_help(void);

int cli_validate_files(CliArgs *args);

#endif
