#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fds[2];
    if (pipe(fds) == -1) { perror("pipe"); exit(1); }

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // ---- Child: read numbers and print sum
        close(fds[1]);                // close write end
        int x, sum = 0;
        while (read(fds[0], &x, sizeof(x)) == sizeof(x)) {
            sum += x;
        }
        close(fds[0]);
        printf("Sum = %d\n", sum);    // expect 55
        return 0;
    }

    // ---- Parent: write 1..10 then close
    close(fds[0]); // close read end
    for (int i = 1; i <= 10; i++) {
        if (write(fds[1], &i, sizeof(i)) != sizeof(i)) { perror("write"); break; }
    }
    close(fds[1]);

    int status;
    waitpid(pid, &status, 0);
    return 0;
}