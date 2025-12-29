#include "tsh.h"
#include <sys/wait.h>

static size_t split_stages(char **argv, char ***stage, size_t max)
{
    size_t n = 0;
    stage[n++] = argv;

    for (size_t i = 0; argv[i] != NULL && n < max; i++) {
        if (strcmp(argv[i], "|") == 0) {
            argv[i] = NULL;
            stage[n++] = &argv[i + 1];
        }
    }
    return n;
}

int tsh_pipeline(char **argv)
{
    char **stage[TSH_MAX_ARGS];
    size_t stages = split_stages(argv, stage, TSH_MAX_ARGS);

    if (stages == 1) {
        return tsh_run(argv);
    }

    int in_fd = 0;
    for (size_t s = 0; s < stages; s++) {
        int fd[2] = { -1, -1 };
        if (s + 1 < stages && pipe(fd) < 0) {
            perror("tsh: pipe");
            return 1;
        }
        if (fork() == 0) {
            if (in_fd != 0) {
                dup2(in_fd, 0);
                close(in_fd);
            }
            if (fd[1] != -1) {
                dup2(fd[1], 1);
                close(fd[1]);
            }
            if (fd[0] != -1) {
                close(fd[0]);
            }
            if (tsh_redirect(stage[s]) < 0) {
                _exit(1);
            }
            execvp(stage[s][0], stage[s]);
            fprintf(stderr, "tsh: %s: not found\n", stage[s][0]);
            _exit(127);
        }
        if (in_fd != 0) {
            close(in_fd);
        }
        if (fd[1] != -1) {
            close(fd[1]);
        }
        in_fd = fd[0];
    }

    int status = 0;
    while (wait(&status) > 0) {
    }
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}
