#include "tsh.h"
#include <sys/wait.h>

static size_t split_stages(char **argv, char ***stage, size_t max)
{
    size_t n = 0;
    stage[n++] = argv;

    for (size_t i = 0; argv[i] != NULL && n < max; i++) {
        if (strcmp(argv[i], "|") == 0) {
            argv[i] = NULL;
            stage[n++] = &argv[i + 1];
        }
    }
    return n;
}

int tsh_pipeline(char **argv)
{
    char **stage[TSH_MAX_ARGS];
    size_t stages = split_stages(argv, stage, TSH_MAX_ARGS);

    if (stages == 1) {
        return tsh_run(argv);
    }
    return 0;
}
