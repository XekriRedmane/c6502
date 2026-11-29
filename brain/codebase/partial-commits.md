# Committing part of a file's changes

- `git add -p` and the other interactive flags don't work in this environment. To put one file's changes in separate commits, stage a chosen version without touching the working copy.
  - Chosen hunks: a script takes them from `git diff -U3 -- FILE` and stages them with `git apply --cached`.
  - A chosen version of the whole file, such as a test file holding only some of its `TEST_CASE`s or a README with its second change undone: `git hash-object -w --stdin` on the text, then `git update-index --cacheinfo 100644,<blob>,<path>`.
  - After the commit the working copy still has every change, and the next `git add` stages the rest.
- A fix for an earlier commit of the series goes in with `git commit --fixup=<hash>` and `GIT_SEQUENCE_EDITOR=true git rebase -i --autosquash <base>`, which runs without an editor.
- Order the commits so that none links to a file a later commit adds.
- `git commit` takes everything staged, including a `git rm` made long before for a later commit, which once carried a test module's deletion into an unrelated commit. Stage a removal only when its commit is next.
- When a hook denies a command, nothing in it runs, so a `git add` chained after a denied commit leaves its file staged for the wrong commit. On 29 Nov 2026 the no-comments gate denied two commands that each committed one file and then staged the next, and the following command committed the staged first file under the third file's message and pushed it, so 2b4cd726 carries the wrong message on main. Put `git diff --cached --stat &&` at the front of every commit command, to show what the commit takes, and give each `git add` a command of its own.

Related: [[codebase/worktree-guard]], [[codebase/comment-cleanup]], [[codebase/git-bash-on-windows]], [[principles/one-step-per-command]]
