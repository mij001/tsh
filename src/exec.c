#include "tsh.h"
#include <sys/wait.h>

int tsh_run(char **argv)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("tsh: fork");
        return 1;
    }
    if (pid == 0) {
        execvp(argv[0], argv);
        fprintf(stderr, "tsh: %s: not found\n", argv[0]);
        _exit(127);
    }

    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
