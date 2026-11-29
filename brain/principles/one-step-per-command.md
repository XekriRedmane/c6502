# One State-Changing Step per Command

Give each step that changes state, such as staging, committing, pushing, appending to a file, or rewriting a file, a Bash call of its own, and read its result before starting the next.

**Why:** When a call chains several such steps, a denial, a hang, or an early failure stops the later ones without a visible sign, and the next call acts on state that no step produced. A hook's denial runs nothing in the command. A command that reads stdin waits until its timeout and drops everything after it. A guard refuses the whole of a mixed pipeline. After a denied `git add`, a later commit took the earlier file under the wrong message and pushed it to main.

**Pattern:**
- Put `git diff --cached --stat &&` in front of a commit, so that the call shows what the commit takes.
- Never push in the same call as the commit.
- Chain with `&&` only steps where a failure should stop the rest.

**Evidence:** [[codebase/partial-commits]], [[codebase/long-runs-and-scratch-scripts]], [[codebase/worktree-guard]].
