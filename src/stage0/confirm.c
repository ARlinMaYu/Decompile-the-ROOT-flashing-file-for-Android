#include "payload.h"

#include <string.h>

bool confirm_stage0_baseline(struct payload_ctx *ctx)
{
    char buf[64] = {0};

    if (kernel_read_virtual(ctx, ctx->boot_id_hash, buf, sizeof(buf)) != 0)
        return false;

    return false;
}

bool confirm_stage0_cycle(struct payload_ctx *ctx)
{
    (void)ctx;
    return false;
}

bool read_validated_result(struct payload_ctx *ctx, void *out, size_t len)
{
    (void)ctx;
    (void)out;
    (void)len;
    return false;
}

bool confirm_validation(struct payload_ctx *ctx)
{
    (void)ctx;
    return false;
}

