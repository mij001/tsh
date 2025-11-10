check "runs a command" "echo hello" "hello"
check "args reach the command" "echo one two" "one two"
check "missing command reports" "nosuchcmd" "tsh: nosuchcmd: not found"
