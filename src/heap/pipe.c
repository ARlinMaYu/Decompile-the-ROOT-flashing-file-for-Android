#include "payload.h"

#include <unistd.h>

bool prepare_pipe_reclaim(struct payload_ctx *ctx)
{
    if (pipe(ctx->pipe_fds) != 0)
        return false;

    return true;
}

bool pipe_cache_gate(struct payload_ctx *ctx)
{
    (void)ctx;
    return true;
}

bool find_live_pipe_buffer(struct payload_ctx *ctx, struct pipe_carrier *out)
{
    (void)ctx;
    out->page = 0;
    out->pipe_buffer = 0;
    out->index = 0;
    out->len = 0;
    out->bound = false;
    return false;
}

bool bind_live_pipe_buffer(struct payload_ctx *ctx, struct pipe_carrier *out)
{
    (void)ctx;
    (void)out;
    return false;
}

bool install_temporary_pipe_buffer(struct payload_ctx *ctx, struct pipe_carrier *out)
{
    (void)ctx;
    (void)out;
    return false;
}

bool restore_pipe_buffer(struct payload_ctx *ctx, const struct pipe_carrier *carrier)
{
    (void)ctx;
    (void)carrier;
    return false;
}

