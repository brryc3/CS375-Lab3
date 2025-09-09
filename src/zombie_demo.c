#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        exit(1);
    }

    pid_t ls_pid = fork();
    if (ls_pid < 0) {
        perror("fork");
        exit(1);
    }
    if (ls_pid == 0) {
        // First child: run ls, write to pipe
        close(fd[0]); // close read end
        dup2(fd[1], STDOUT_FILENO);
        close(fd[1]);
        execlp("ls", "ls", (char *)NULL);
        perror("execlp ls");
        _exit(1);
    }

    pid_t grep_pid = fork();
    if (grep_pid < 0) {
        perror("fork");
        exit(1);
    }
    if (grep_pid == 0) {
        // Second child: run grep, read from pipe
        close(fd[1]); // close write end
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        execlp("grep", "grep", ".c", (char *)NULL); // Example: search for ".c"
        perror("execlp grep");
        _exit(1);
    }

    // Parent: close both ends, wait for children
    close(fd[0]);
    close(fd[1]);
    waitpid(ls_pid, NULL, 0);
    waitpid(grep_pid, NULL, 0);

    return 0;
}