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
        fputs(line, stdout);
    }
    return 0;
}
