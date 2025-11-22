#include "tsh.h"

int main(void)
{
    char line[TSH_MAX_LINE];
    int interactive = isatty(STDIN_FILENO);

    while (1) {
        if (interactive) {
            fputs("tsh$ ", stdout);
            fflush(stdout);
        }
        if (fgets(line, sizeof(line), stdin) == NULL) {
            fputc('\n', stdout);
            break;
        }
        char *argv[TSH_MAX_ARGS];
        size_t n = tsh_split(line, argv, TSH_MAX_ARGS);
        if (n == TSH_PARSE_ERR || n == 0) {
            continue;
        }
        int quit = 0;
        if (tsh_builtin(argv, &quit) < 0) {
            tsh_run(argv);
        }
        if (quit) {
            break;
        }
    }
    return 0;
}
