#include "payload.h"

#include <stdio.h>
#include <string.h>

static void usage(const char *prog)
{
    fprintf(stderr,
            "usage: %s [--dry-run]\n"
            " 关于安卓的越狱ROOT文件相关的反编译\n",
            prog);
}

int main(int argc, char **argv)
{
    struct payload_ctx ctx = {0};
    enum stage_result rc;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--dry-run") == 0)
            continue;
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            usage(argv[0]);
            return 0;
        }
        usage(argv[0]);
        return 2;
    }

    rc = exploit_attempt(&ctx);

    printf("stage result: %d\n", (int)rc);
    return rc == STAGE_OK ? 0 : 1;
}

