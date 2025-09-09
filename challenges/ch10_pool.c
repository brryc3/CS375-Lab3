#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <max_concurrency> <task1> [task2 ...]\n", argv[0]);
        return 1;
    }

    int max_conc = atoi(argv[1]);
    if (max_conc <= 0) {
        fprintf(stderr, "max_concurrency must be > 0\n");
        return 1;
    }

    int active = 0;   // active children
    int next_task = 2; // argv index of next task
    int total = argc - 2;

    while (next_task < argc || active > 0) {
        // Spawn new children if under limit
        while (active < max_conc && next_task < argc) {
            pid_t pid = fork();
            if (pid < 0) { perror("fork"); exit(1); }

            if (pid == 0) {
                // Child: simulate task work
                printf("[worker %d] start task %s\n", getpid(), argv[next_task]);
                sleep(2); // pretend to do work
                printf("[worker %d] finish task %s\n", getpid(), argv[next_task]);
                exit(0);
            }

            printf("[parent] spawned child %d for task %s\n", pid, argv[next_task]);
            active++;
            next_task++;
        }

        // Reap finished children (non-blocking)
        int status;
        pid_t done = waitpid(-1, &status, 0); // block until at least 1 finishes
        if (done > 0) {
            active--;
            if (WIFEXITED(status)) {
                printf("[parent] child %d exited %d\n", done, WEXITSTATUS(status));
            }
        }
    }

    printf("[parent] all %d tasks finished\n", total);
    return 0;
}