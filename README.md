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
