#include "tsh.h"
#include <sys/wait.h>
#include <signal.h>

int main(void)
{
    char line[TSH_MAX_LINE];
    int interactive = isatty(STDIN_FILENO);
    int status = 0;

    signal(SIGINT, SIG_IGN);

    while (1) {
        while (waitpid(-1, NULL, WNOHANG) > 0) {
        }
        if (interactive) {
            fputs("tsh$ ", stdout);
            fflush(stdout);
        }
        if (fgets(line, sizeof(line), stdin) == NULL) {
            fputc('\n', stdout);
            break;
        }
        char *argv[TSH_MAX_ARGS];
        char expanded[TSH_MAX_LINE];
        tsh_expand(line, expanded, sizeof(expanded), status);
        size_t n = tsh_split(expanded, argv, TSH_MAX_ARGS);
        if (n == TSH_PARSE_ERR || n == 0) {
            continue;
        }
        int quit = 0;
        int rc = tsh_builtin(argv, &quit);
        if (rc < 0) {
            rc = tsh_pipeline(argv);
        }
        status = rc;
        if (quit) {
            break;
        }
    }
    return status;
}
