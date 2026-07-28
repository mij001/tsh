# tsh

A small shell in C99. Written to have something of my own to run inside tessel.

No line editing, no job control, no globbing. It runs commands, pipes them
together, redirects them and expands a few things.

## Build

```
make build
./bin/tsh
```

It also takes a script or a single command:

```
./bin/tsh script.tsh
./bin/tsh -c 'echo hello | tr a-z A-Z'
```

## What it does

| thing              | example                       |
|--------------------|-------------------------------|
| run a command      | `ls -l /tmp`                  |
| quoting            | `echo "a b" 'c d'`            |
| redirect out       | `echo hi > out`               |
| append             | `echo more >> out`            |
| redirect in        | `sort < out`                  |
| pipes              | `cat out \| grep hi \| wc -l` |
| background         | `sleep 10 &`                  |
| last exit status   | `echo $?`                     |
| environment        | `echo $HOME`                  |
| comments           | `echo hi # ignored`           |
| builtins           | `cd`, `exit`                  |

Single quotes do not expand, double quotes do. Ctrl-c goes to the running
command, not to the shell.

## Tests

Each case feeds a script to the shell and compares what comes back.

```
make test
```
