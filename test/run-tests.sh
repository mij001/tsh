#!/bin/sh
# feed a script to tsh and compare what comes back
cd "$(dirname "$0")/.."
pass=0
fail=0

check()
{
    desc=$1
    script=$2
    want=$3
    got=$(printf '%s\n' "$script" | ./bin/tsh 2>&1)
    if [ "$got" = "$want" ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        printf 'FAIL %s\n  want: %s\n  got:  %s\n' "$desc" "$want" "$got"
    fi
}

. ./test/cases.sh

printf '%d passed, %d failed\n' "$pass" "$fail"
[ "$fail" -eq 0 ]
