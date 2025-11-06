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
        for (size_t i = 0; i < n; i++) {
            puts(argv[i]);
        }
    }
    return 0;
}
