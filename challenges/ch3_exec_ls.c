#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); exit(1); }

    if (pid == 0) {
        // Child: replace image with "ls -la" (search via PATH)
        execlp("ls", "ls", "-la", NULL);
        // If we’re here, exec failed:
        perror("execlp ls -la");
        exit(1);
    }

    // Parent: wait, then print final message
    int status;
    waitpid(pid, &status, 0);
    printf("[parent] child %d finished%s\n",
           pid, WIFEXITED(status) ? "" : " (abnormal)");
    return 0;
}
