#include "tsh.h"
#include <sys/wait.h>
#include <signal.h>

int main(int argc, char **argv_in)
{
    char line[TSH_MAX_LINE];
    FILE *in = stdin;

    if (argc > 2 && strcmp(argv_in[1], "-c") == 0) {
        snprintf(line, sizeof(line), "%s\n", argv_in[2]);
        in = fmemopen(line, strlen(line), "r");
    } else if (argc > 1) {
        in = fopen(argv_in[1], "r");
        if (in == NULL) {
            fprintf(stderr, "tsh: %s: cannot open\n", argv_in[1]);
            return 1;
        }
    }
    int interactive = isatty(STDIN_FILENO) && in == stdin;
    int status = 0;

    signal(SIGINT, SIG_IGN);

    while (1) {
        while (waitpid(-1, NULL, WNOHANG) > 0) {
        }
        if (interactive) {
            fputs("tsh$ ", stdout);
            fflush(stdout);
        }
        if (fgets(line, sizeof(line), in) == NULL) {
            if (interactive) {
                fputc('\n', stdout);
            }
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
