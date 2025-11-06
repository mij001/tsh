#include "tsh.h"

size_t tsh_split(char *line, char **argv, size_t max)
{
    size_t n = 0;
    char *p = line;

    while (*p != '\0' && n < max - 1) {
        while (*p == ' ' || *p == '\t' || *p == '\n') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        argv[n++] = p;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\n') {
            p++;
        }
        if (*p != '\0') {
            *p++ = '\0';
        }
    }
    argv[n] = NULL;
    return n;
}
