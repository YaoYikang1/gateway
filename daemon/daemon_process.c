#include "daemon_process.h"
#include <stdlib.h>
#include <string.h>
#include "thirdparty/log.c/log.h"
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <errno.h>

int daemon_process_init(SubProcess *subprocess, const char *name)
{
    subprocess->args = malloc(sizeof(char *) * 3);
    if (subprocess->args == NULL) {
        log_error("malloc args failed");
        return -1;
    }

    subprocess->name = malloc(strlen(name) + 1);
    if (subprocess->name == NULL) {
        log_error("malloc name failed");
        free(subprocess->args);
        return -1;
    }

    strcpy(subprocess->name, name);
    subprocess->pid = -1;

    // 这里写你的可执行文件名称
    subprocess->args[0] = "gateway";
    subprocess->args[1] = (char *)name;
    subprocess->args[2] = NULL;

    return 0;
}

int daemon_process_start(SubProcess *subprocess)
{
    log_info("Starting subprocess %s", subprocess->name);

    pid_t pid = fork();
    if (pid < 0) {
        log_error("fork error");
        return -1;
    }

    if (pid == 0) {
        // ======================== 【关键修复】 ========================
        // 把 execve 换成 execvp !!!
        // ==============================================================
        execvp(subprocess->args[0], subprocess->args);

        // 失败才会走到这里
        log_error("execvp failed %s errno=%d", subprocess->name, errno);
        exit(EXIT_FAILURE);
    }

    subprocess->pid = pid;
    return 0;
}

int daemon_process_stop(SubProcess *subprocess)
{
    log_info("Stopping subprocess %s", subprocess->name);
    kill(subprocess->pid, SIGTERM);
    waitpid(subprocess->pid, NULL, 0);
    return 0;
}