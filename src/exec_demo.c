#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        // Child: replace with 'ls -1' (search PATH)
        printf("[child] about to exec ls -1\n");
        execlp("ls", "ls", "-1", (char *)NULL);
        // if exec returns, it failed
        perror("execlp");
        _exit(1);
    } else {
        waitpid(pid, NULL, 0);
        printf("[parent] child finished exec\n");
        return 0;
    }
}