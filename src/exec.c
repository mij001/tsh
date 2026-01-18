#include "tsh.h"
#include <sys/wait.h>
#include <fcntl.h>
#include <signal.h>

int tsh_run(char **argv)
{
    pid_t pid = fork();

    if (pid < 0) {
        perror("tsh: fork");
        return 1;
    }
    if (pid == 0) {
        signal(SIGINT, SIG_DFL);
        if (tsh_redirect(argv) < 0) {
            _exit(1);
        }
        execvp(argv[0], argv);
        fprintf(stderr, "tsh: %s: not found\n", argv[0]);
        _exit(127);
    }

    int status = 0;
    waitpid(pid, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : 1;
}

int tsh_redirect(char **argv)
{
    for (size_t i = 0; argv[i] != NULL; i++) {
        int flags = 0;
        int fd_no = 1;

        if (strcmp(argv[i], ">") == 0) {
            flags = O_WRONLY | O_CREAT | O_TRUNC;
        } else if (strcmp(argv[i], ">>") == 0) {
            flags = O_WRONLY | O_CREAT | O_APPEND;
        } else if (strcmp(argv[i], "<") == 0) {
            flags = O_RDONLY;
            fd_no = 0;
        } else {
            continue;
        }
        if (argv[i + 1] == NULL) {
            fprintf(stderr, "tsh: expected a file after %s\n", argv[i]);
            return -1;
        }
        int fd = open(argv[i + 1], flags, 0644);
        if (fd < 0) {
            perror("tsh: open");
            return -1;
        }
        dup2(fd, fd_no);
        close(fd);
        argv[i] = NULL;
        i++;
    }
    return 0;
}
