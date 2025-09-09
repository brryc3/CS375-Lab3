#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    // ---- Child A: uses execl ----
    pid_t a = fork();
    if (a < 0) { perror("fork A"); exit(1); }
    if (a == 0) {
        // execl(path, argv0, arg1, arg2, ..., NULL)
        execl("/bin/echo", "echo", "one", "two", NULL);
        perror("execl echo");
        exit(1);
    }

    // ---- Child B: uses execv ----
    pid_t b = fork();
    if (b < 0) { perror("fork B"); exit(1); }
    if (b == 0) {
        // Build argv array for execv (NULL-terminated)
        char *argv[] = { "echo", "one", "two", NULL };
        execv("/bin/echo", argv);
        perror("execv echo");
        exit(1);
    }

    // Parent: wait for both children (order may vary)
    for (int i = 0; i < 2; i++) {
        int status;
        pid_t p = wait(&status);
        if (p > 0 && WIFEXITED(status)) {
            printf("[parent] child %d exit %d\n", p, WEXITSTATUS(status));
        }
    }
    return 0;
}