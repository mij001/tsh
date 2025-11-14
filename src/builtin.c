#include "tsh.h"

int tsh_builtin(char **argv, int *quit)
{
    if (strcmp(argv[0], "exit") == 0) {
        *quit = 1;
        return 0;
    }
    if (strcmp(argv[0], "cd") == 0) {
        const char *dir = argv[1] ? argv[1] : getenv("HOME");
        if (dir == NULL || chdir(dir) != 0) {
            fprintf(stderr, "tsh: cd: %s\n", dir ? dir : "no home");
            return 1;
        }
        return 0;
    }
    return -1;
}
