#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // Child: exit immediately
        printf("[child] PID=%d exiting now\n", getpid());
        exit(0);
    }

    // Parent: sleep before wait → child becomes zombie
    printf("[parent] PID=%d sleeping 10s, child=%d becomes zombie\n",
           getpid(), pid);
    sleep(10);

    int status;
    waitpid(pid, &status, 0);
    printf("[parent] collected child %d, zombie cleared\n", pid);
    return 0;
}