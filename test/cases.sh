check "runs a command" "echo hello" "hello"
check "args reach the command" "echo one two" "one two"
check "missing command reports" "nosuchcmd" "tsh: nosuchcmd: not found"
check "exit stops the shell" "exit
echo after" ""
check "cd changes directory" "cd /tmp
pwd" "/tmp"
check "double quotes hold spaces" 'echo "a b" c' "a b c"
check "single quotes hold spaces" "echo 'x  y'" "x  y"
check "unterminated quote is reported" 'echo "abc' "tsh: unterminated \" quote"
check "status of a good command" "true
echo \$?" "0"
check "status of a bad command" "false
echo \$?" "1"
check "env var expands" "echo \$HOME" "$HOME"
check "unset var is empty" "echo [\$NOPE_XYZ]" "[]"
check "single quotes do not expand" "echo '\$HOME'" '$HOME'
check "double quotes do expand" "echo \"\$HOME\"" "$HOME"
check "redirect out and read back" "echo hi > /tmp/tsh_t1
cat /tmp/tsh_t1" "hi"
check "append adds a line" "echo a > /tmp/tsh_t2
echo b >> /tmp/tsh_t2
cat /tmp/tsh_t2" "a
b"
check "redirect in" "echo zz > /tmp/tsh_t3
cat < /tmp/tsh_t3" "zz"
check "two stage pipeline" "echo hello | cat" "hello"
check "three stage pipeline" "printf 'a\\nb\\nc\\n' | grep -v b | tr a-z A-Z" "A
C"
check "comment is ignored" "echo hi # trailing words" "hi"
check "hash in quotes is kept" "echo '# not a comment'" "# not a comment"
