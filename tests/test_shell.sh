#!/bin/sh
# Builds the shell with the project's warning flags and checks its behaviour.
set -u

CC=${CC:-gcc}
CFLAGS="-Wall -Werror -Wextra -pedantic -std=gnu89"
cd "$(dirname "$0")/.." || exit 1

echo "compiling with: $CC $CFLAGS"
$CC $CFLAGS ./*.c -o hsh || exit 1

passed=0
failed=0

report() {
	if [ "$2" = "$3" ]; then
		passed=$((passed + 1))
	else
		failed=$((failed + 1))
		printf 'FAIL %s\n  expected [%s]\n  got      [%s]\n' "$1" "$2" "$3"
	fi
}

run() { printf '%s\n' "$1" | ./hsh 2>/dev/null; }
status_of() { printf '%s\n' "$1" | ./hsh >/dev/null 2>&1; echo $?; }
errors_of() { printf '%s\n' "$1" | ./hsh 2>&1 >/dev/null; }

report "command found on PATH" "hello" "$(run 'echo hello')"
report "arguments are passed through" "a b c" "$(run '/bin/echo a b c')"
report "absolute path command" "direct" "$(run '/bin/echo direct')"
report "several commands in a row" "one
two" "$(run 'echo one
echo two')"
report "blank lines are ignored" "" "$(run '

')"
report "pwd after cd" "/tmp" "$(run 'cd /tmp
pwd')"
report "env lists PATH once" "1" "$(run 'env' | grep -c '^PATH=')"
report "setenv adds a variable" "SHELLTEST=yes" \
	"$(run 'setenv SHELLTEST yes
env' | grep '^SHELLTEST=')"
report "setenv is passed to children" "1" \
	"$(run 'setenv INHERIT ok
/usr/bin/env' | grep -c '^INHERIT=ok$')"
report "unsetenv removes a variable" "0" \
	"$(run 'setenv GONE 1
unsetenv GONE
env' | grep -c '^GONE=' || true)"
report "exit with a status" "7" "$(status_of 'exit 7')"
report "exit keeps the last status" "1" "$(status_of 'false
exit')"
report "failed command status" "1" "$(status_of 'false')"
report "command not found status" "127" "$(status_of 'nosuchcommand_xyz')"
report "command not found message" "./hsh: 1: nosuchcommand_xyz: not found" \
	"$(errors_of 'nosuchcommand_xyz')"
report "cd failure status" "2" "$(status_of 'cd /no/such/dir')"
report "cd failure message" "./hsh: 1: cd: can't cd to /no/such/dir" \
	"$(errors_of 'cd /no/such/dir')"
report "exit with a bad number" "2" "$(status_of 'exit abc')"
report "exit bad number message" "./hsh: 1: exit: Illegal number: abc" \
	"$(errors_of 'exit abc')"
report "end of input keeps the last status" "3" \
	"$(printf 'false\nexit 3\n' | ./hsh >/dev/null 2>&1; echo $?)"
report "line numbers count only real lines" "./hsh: 2: nope_xyz: not found" \
	"$(errors_of 'echo first
nope_xyz')"

printf 'echo from a script file\n' > /tmp/shell_script_test
report "child can read the rest of stdin" "hello" \
	"$(printf 'cat\nhello\n' | ./hsh 2>/dev/null)"
report "reads a script file" "from a script file" "$(./hsh /tmp/shell_script_test)"
report "missing script file status" "127" \
	"$(./hsh /no/such/script >/dev/null 2>&1; echo $?)"
rm -f /tmp/shell_script_test

if command -v script >/dev/null 2>&1; then
	prompt_out=$(printf 'exit\n' | script -qec "./hsh" /dev/null | tr -d '\r')
	case "$prompt_out" in
		*'$ '*) report "interactive prompt" "shown" "shown" ;;
		*) report "interactive prompt" "shown" "$prompt_out" ;;
	esac
fi

printf '\n%d passed, %d failed\n' "$passed" "$failed"
[ "$failed" -eq 0 ]
