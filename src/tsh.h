#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define TSH_MAX_LINE 4096
#define TSH_MAX_ARGS 128

size_t tsh_split(char *line, char **argv, size_t max);
int tsh_run(char **argv);
int tsh_builtin(char **argv, int *quit);
