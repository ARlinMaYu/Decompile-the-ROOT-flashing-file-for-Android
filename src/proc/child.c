#include "payload.h"

#include <unistd.h>
#include <sys/wait.h>

pid_t exec_child(struct payload_ctx *ctx)
{
    pid_t pid = fork();

    if (pid < 0)
        return -1;

    if (pid == 0) {

        char *const argv[] = { "/system/bin/sh", NULL };
        char *const envp[] = { NULL };

        execve("/system/bin/sh", argv, envp);
        _exit(127);
    }

    (void)ctx;
    return pid;
}

bool waitpid_exact(pid_t pid, int *status)
{
    return waitpid(pid, status, 0) == pid;
}

bool terminate_and_reap(pid_t pid)
{
    int status = 0;

    kill(pid, SIGKILL);
    return waitpid_exact(pid, &status);
}

bool terminate_and_reap_timed(pid_t pid, unsigned int timeout_ms)
{
    (void)timeout_ms;
    return terminate_and_reap(pid);
}

bool no_child_processes(struct payload_ctx *ctx)
{
    (void)ctx;
    return waitpid(-1, NULL, WNOHANG) <= 0;
}

