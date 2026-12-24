#!/bin/bash
# no-python-stdin.sh: PreToolUse hook on Bash.
#
# Refuses a command that runs `python -`, which reads the program from
# stdin. In Git Bash on Windows it hangs, even with `< /dev/null`, and a
# Python left behind that way has kept a core busy for hours. Quoted
# text is left out of the search, so a commit message or a grep pattern
# can name the command, and `bash -c "python -"` gets past the hook. The
# body of a heredoc isn't left out, so text there that names it is refused.

if ! command -v jq > /dev/null 2>&1; then
    echo "no-python-stdin.sh: jq not found, so commands are not checked" >&2
    exit 0
fi

command=$(jq -r '.tool_input.command // empty')
unquoted=$(printf '%s' "$command" | sed -zE "s/\"(\\\\.|[^\"\\\\])*\"//g; s/'[^']*'//g")

if printf '%s' "$unquoted" |
    grep -qE '(^|[[:space:];&|(`/])python[0-9.]*(\.exe)?([[:space:]]+-[bBdEiIOPqsSuvx]+)*[[:space:]]+-([[:space:];&|<>)`]|$)'; then
    jq -n '{hookSpecificOutput: {hookEventName: "PreToolUse",
        permissionDecision: "deny",
        permissionDecisionReason: "`python -` hangs on this machine. Write the program to a file and run `python FILE`, or use `python -c` for one line."}}'
fi
exit 0
