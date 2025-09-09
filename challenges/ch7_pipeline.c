#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <pattern>\n", argv[0]);
        return 1;
    }

    int fds[2];
    if (pipe(fds) == -1) { perror("pipe"); exit(1); }

    // Child 1: run "ls", stdout -> pipe write end
    pid_t c1 = fork();
    if (c1 < 0) { perror("fork c1"); exit(1); }
    if (c1 == 0) {
        close(fds[0]);                 // don't read
        if (dup2(fds[1], STDOUT_FILENO) == -1) { perror("dup2 ls"); exit(1); }
        close(fds[1]);
        execlp("ls", "ls", NULL);
        perror("execlp ls");
        exit(1);
    }

    // Child 2: run "grep <pattern>", stdin <- pipe read end
    pid_t c2 = fork();
    if (c2 < 0) { perror("fork c2"); exit(1); }
    if (c2 == 0) {
        close(fds[1]);                 // don't write
        if (dup2(fds[0], STDIN_FILENO) == -1) { perror("dup2 grep"); exit(1); }
        close(fds[0]);
        execlp("grep", "grep", argv[1], NULL);
        perror("execlp grep");
        exit(1);
    }

    // Parent: close both ends and wait
    close(fds[0]);
    close(fds[1]);
    int status;
    waitpid(c1, &status, 0);
    waitpid(c2, &status, 0);
    return 0;
}