#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    // Build path to ./worker (assumes we run from repo root or set cwd)
    const char *worker_path = "./worker";

    // Environment for execle: MUST be NULL-terminated
    char *const envp[] = { "MYVAR=hello", NULL };

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // Child: run worker with some sample args and custom env
        // argv[0] should be program name; add any other args after
        execle(worker_path, "worker", "arg1", "arg2", NULL, envp);
        perror("execle worker");
        exit(1);
    }

    // Parent: wait
    int status;
    waitpid(pid, &status, 0);
    printf("[parent] worker pid %d finished%s\n",
           pid, WIFEXITED(status) ? "" : " (abnormal)");
    return 0;
}