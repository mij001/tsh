build:
	gcc -Wall -Wextra -g -std=c99 -D_POSIX_C_SOURCE=200809L ./src/*.c -o ./bin/tsh

run:
	./bin/tsh

test:
	sh ./test/run-tests.sh

clean:
	rm -f ./bin/*

.PHONY: build run test clean
