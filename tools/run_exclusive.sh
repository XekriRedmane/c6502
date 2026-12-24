#!/bin/bash
# Runs a command while holding the machine-wide lock /c/w/heavy.lock, so
# that only one build or test run uses the CPU at a time. A build already
# takes every core (MSVC's /MP and MSBuild's /m), so agents working in
# parallel run each configure, build, c6502_tests, check-golden,
# check-frozen, and fuzzing run through this script and take turns.
#
#   bash tools/run_exclusive.sh LABEL COMMAND [ARGS...]
#
# The lock is a directory, since mkdir is atomic. Its `owner` file holds
# the holder's PID, label, and start time. A lock whose holder is no
# longer running (a stopped task), or that has had no owner file for a
# minute (a holder killed between its mkdir and its write), is removed.
# A dead holder whose PID another process has since been given counts as
# running until that process ends. Two waiting scripts can find the same
# dead holder, and the slower one would then remove the lock that the
# other had taken, so a script removes a lock only while it holds a
# second one, `$lock.takeover`, and only after it has read the holder
# again. RUN_EXCLUSIVE_LOCK names another lock directory, and
# RUN_EXCLUSIVE_POLL the whole number of seconds between two tries, for
# a test. The command's exit status is this script's.
lock=${RUN_EXCLUSIVE_LOCK:-/c/w/heavy.lock}
label=$1
shift
mkdir -p "$(dirname "$lock")"
waited=0
# Returns whether the lock is a dead holder's or has had no owner for a
# minute.
abandoned() {
  local holder
  holder=$(cut -d' ' -f1 "$lock/owner" 2>/dev/null)
  if [ -n "$holder" ]; then
    ! kill -0 "$holder" 2>/dev/null
  else
    [ -n "$(find "$lock" -maxdepth 0 -mmin +1 2>/dev/null)" ]
  fi
}
while ! mkdir "$lock" 2>/dev/null; do
  if abandoned && mkdir "$lock.takeover" 2>/dev/null; then
    if abandoned; then
      echo "run_exclusive: removing the abandoned lock of $(cat "$lock/owner" 2>/dev/null || echo "no owner")"
      rm -rf "$lock"
    fi
    rmdir "$lock.takeover"
    continue
  fi
  # A script killed during a takeover leaves `$lock.takeover` behind. Five
  # minutes is far longer than a takeover takes.
  find "$lock.takeover" -maxdepth 0 -mmin +5 -exec rmdir {} \; 2>/dev/null
  sleep "${RUN_EXCLUSIVE_POLL:-15}"
  waited=$((waited + ${RUN_EXCLUSIVE_POLL:-15}))
done
trap '[ "$(cut -d" " -f1 "$lock/owner" 2>/dev/null)" = "$$" ] && rm -rf "$lock"' EXIT
echo "$$ $label $(date +%H:%M:%S)" > "$lock/owner"
echo "run_exclusive: $label got the lock after ${waited}s of waiting"
"$@"
