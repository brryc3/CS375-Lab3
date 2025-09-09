#include <stdio.h>
#include <stdlib.h>

extern char **environ;

int main(int argc, char *argv[]) {
    printf("[worker] argv (%d):", argc);
    for (int i = 0; i < argc; i++) printf(" \"%s\"", argv[i]);
    printf("\n");

    const char *my = getenv("MYVAR");
    if (my) {
        printf("[worker] MYVAR=%s\n", my);
    } else {
        printf("[worker] MYVAR is not set\n");
    }
    return 0;
}