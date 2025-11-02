#include "tsh.h"

int main(void)
{
    char line[TSH_MAX_LINE];

    while (1) {
        fputs("tsh$ ", stdout);
        fflush(stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            fputc('\n', stdout);
            break;
        }
        fputs(line, stdout);
    }
    return 0;
}
