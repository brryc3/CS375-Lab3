#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <num_children>\n", argv[0]);
        exit(1);
    }

    int N = atoi(argv[1]);
    if (N <= 0) {
        fprintf(stderr, "Number of children must be > 0\n");
        exit(1);
    }

    for (int i = 0; i < N; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            // Child process
            printf("Child %d (PID=%d) running...\n", i, getpid());
            exit(i + 1);  // Exit code = index + 1
        }
    }

    // Parent process: wait for all children
    for (int i = 0; i < N; i++) {
        int status;
        pid_t child_pid = wait(&status);

        if (WIFEXITED(status)) {
            printf("Child %d exited with status %d\n",
                   child_pid, WEXITSTATUS(status));
        }
    }

    return 0;
}