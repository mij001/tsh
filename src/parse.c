#include "tsh.h"
#include <ctype.h>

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
    char quote = 0;

    while (in[i] != '\0' && o + 1 < max) {
        if (quote == 0 && (in[i] == '\'' || in[i] == '"')) {
            quote = in[i];
            out[o++] = in[i++];
            continue;
        }
        if (quote != 0 && in[i] == quote) {
            quote = 0;
            out[o++] = in[i++];
            continue;
        }
        if (quote == '\'') {
            out[o++] = in[i++];
            continue;
        }
        if (quote == 0 && in[i] == '#') {
            break;
        }
        if (in[i] == '$' && in[i + 1] == '?') {
            i += 2;
            o += (size_t)snprintf(out + o, max - o, "%d", status);
            continue;
        }
        if (in[i] == '$' && (isalpha((unsigned char)in[i + 1]) || in[i + 1] == '_')) {
            char name[64];
            size_t k = 0;
            i++;
            while ((isalnum((unsigned char)in[i]) || in[i] == '_') && k + 1 < sizeof(name)) {
                name[k++] = in[i++];
            }
            name[k] = '\0';
            const char *val = getenv(name);
            if (val != NULL) {
                o += (size_t)snprintf(out + o, max - o, "%s", val);
            }
            continue;
        }
        out[o++] = in[i++];
    }
    out[o] = '\0';
}
