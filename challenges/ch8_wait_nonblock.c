#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int sleeps[] = {1, 2, 3};
    pid_t kids[3];

    // Spawn 3 children that sleep 1,2,3 secs and exit
    for (int i = 0; i < 3; i++) {
        pid_t p = fork();
        if (p < 0) {
            perror("fork");
            exit(1);
        }
        if (p == 0) {
            sleep(sleeps[i]);
            _exit(0); // exit code 0
        }
        kids[i] = p;
    }

    // Parent: poll without blocking
    int remaining = 3;
    while (remaining > 0) {
        int status;
        pid_t done = waitpid(-1, &status, WNOHANG);
        if (done > 0) {
            if (WIFEXITED(status)) {
                printf("child %d finished (exit %d)\n", done, WEXITSTATUS(status));
            } else {
                printf("child %d finished (non-exit)\n", done);
            }
            remaining--;
        } else if (done == 0) {
            // No child finished yet — be polite to CPU
            usleep(100000); // 100 ms
        } else {
            perror("waitpid");
            break;
        }
    }
    return 0;
}