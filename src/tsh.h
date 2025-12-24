#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define TSH_MAX_LINE 4096
#define TSH_MAX_ARGS 128
#define TSH_PARSE_ERR ((size_t)-1)

size_t tsh_split(char *line, char **argv, size_t max);
int tsh_run(char **argv);
int tsh_redirect(char **argv);
int tsh_pipeline(char **argv);
int tsh_builtin(char **argv, int *quit);
void tsh_expand(const char *in, char *out, size_t max, int status);
