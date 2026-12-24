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
# the script's PID, its label, its start time, and the PID of the
# command, which is the script's own PID until the command has started.
# A stopped task can leave its command running, so the lock stays until
# both have ended. Processes that the command leaves running don't count.
# A lock whose script and command have both ended, or that has had no
# owner file for a minute (a script killed between its mkdir and its
# write), is removed. A dead PID that another process has since been
# given counts as running until that process ends.
#
# Two waiting scripts can find the same abandoned lock, and the slower
# one would then remove the lock that the other had taken. A script
# therefore removes a lock only while it holds a second one,
# `$lock.takeover`, and only after it has read the owner again.
#
# RUN_EXCLUSIVE_LOCK names another lock directory, and
# RUN_EXCLUSIVE_POLL the whole number of seconds between two tries, for
# a test. The command's exit status is this script's.
lock=${RUN_EXCLUSIVE_LOCK:-/c/w/heavy.lock}
label=$1
shift
mkdir -p "$(dirname "$lock")"
waited=0
# Returns whether the lock's script and command have both ended, or the
# lock has had no owner for a minute. The owner is read again at the end,
# since a holder that ends between the first read and `kill -0` may have
# been followed by a live one.
abandoned() {
  local owner
  owner=$(cat "$lock/owner" 2>/dev/null)
  if [ -n "$owner" ]; then
    ! kill -0 "${owner%% *}" 2>/dev/null && ! kill -0 "${owner##* }" 2>/dev/null &&
      [ "$(cat "$lock/owner" 2>/dev/null)" = "$owner" ]
  else
    [ -n "$(find "$lock" -maxdepth 0 -mmin +1 2>/dev/null)" ]
  fi
}
while ! mkdir "$lock" 2>/dev/null; do
  if abandoned && mkdir "$lock.takeover" 2>/dev/null; then
    if abandoned; then
      echo "run_exclusive: removing the abandoned lock of $(cat "$lock/owner" 2>/dev/null || echo "no owner")"
      rm -rf "$lock" || sleep 1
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
child=
# A signal ends the script while its command runs on, and the lock is
# then left for the next script to remove after the command ends.
release() {
  [ -n "$child" ] && kill -0 "$child" 2>/dev/null && return
  [ "$(cut -d' ' -f1 "$lock/owner" 2>/dev/null)" = "$$" ] && rm -rf "$lock"
}
trap release EXIT
started=$(date +%H:%M:%S)
echo "$$ $label $started $$" > "$lock/owner"
echo "run_exclusive: $label got the lock after ${waited}s of waiting"
"$@" <&0 &
child=$!
# The rename keeps a waiting script from reading a half-written file.
echo "$$ $label $started $child" > "$lock/owner.new" && mv "$lock/owner.new" "$lock/owner"
wait "$child"
