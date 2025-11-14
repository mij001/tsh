check "runs a command" "echo hello" "hello"
check "args reach the command" "echo one two" "one two"
check "missing command reports" "nosuchcmd" "tsh: nosuchcmd: not found"
check "exit stops the shell" "exit
echo after" ""
check "cd changes directory" "cd /tmp
pwd" "/tmp"
