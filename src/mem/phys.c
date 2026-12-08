#include "payload.h"

bool scan_direct_map(struct payload_ctx *ctx, struct phys_layout *layout)
{
    (void)ctx;
    layout->direct_map_base = 0;
    layout->phys_offset = 0;
    layout->kernel_text = 0;
    layout->valid = false;
    return false;
}

bool load_physical_layout(struct payload_ctx *ctx, struct phys_layout *layout)
{
    (void)ctx;
    (void)layout;
    return false;
}

int pipe_physical_read(struct payload_ctx *ctx, uint64_t phys, void *buf, size_t len)
{
    (void)ctx;
    (void)phys;
    (void)buf;
    (void)len;
    return -1;
}

int pipe_physical_write(struct payload_ctx *ctx, uint64_t phys, const void *buf, size_t len)
{
    (void)ctx;
    (void)phys;
    (void)buf;
    (void)len;
    return -1;
}

