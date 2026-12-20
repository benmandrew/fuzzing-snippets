#include "run_bf.h"

#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

#include "bf/interp.h"
#include "bf/ir.h"
#include "bf/read.h"

#define MAX_STEPS 1000

void run_bf(const uint8_t *data, size_t size) {
    static int out_fd = -1, in_fd = -1;
    if (out_fd < 0) {
        out_fd = open("/dev/null", O_WRONLY);
        in_fd = open("/dev/zero", O_RDONLY);
    }
    char *source = malloc(size + 1);
    if (!source) abort();
    memcpy(source, data, size);
    source[size] = '\0';
    clean_whitespace(source);
    struct ReadReturn r = validate(source, strlen(source));
    if (r.type == OK) {
        struct program p = string_to_program(r.value.program_str);
        optimise_program(&p);
        struct context_t ctx = init_context(p);
        for (int i = 0; i < MAX_STEPS; i++)
            if (interp(&ctx, out_fd, in_fd, false)) break;
        free(p.cmds);
    }
    free(source);
}
