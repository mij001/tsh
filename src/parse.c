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
        char *out = p;
        char quote = 0;
        while (*p != '\0') {
            if (quote == 0 && (*p == ' ' || *p == '\t' || *p == '\n')) {
                break;
            }
            if (quote == 0 && (*p == '\'' || *p == '"')) {
                quote = *p++;
                continue;
            }
            if (quote != 0 && *p == quote) {
                quote = 0;
                p++;
                continue;
            }
            *out++ = *p++;
        }
        if (quote != 0) {
            fprintf(stderr, "tsh: unterminated %c quote\n", quote);
            return TSH_PARSE_ERR;
        }
        if (*p != '\0') {
            p++;
        }
        *out = '\0';
    }
    argv[n] = NULL;
    return n;
}

void tsh_expand(const char *in, char *out, size_t max, int status)
{
    size_t o = 0;
    size_t i = 0;

    while (in[i] != '\0' && o + 1 < max) {
        if (in[i] == '$' && in[i + 1] == '?') {
            i += 2;
            o += (size_t)snprintf(out + o, max - o, "%d", status);
            continue;
        }
        out[o++] = in[i++];
    }
    out[o] = '\0';
}
