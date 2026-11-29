# Committing part of a file's changes

- `git add -p` and the other interactive flags don't work in this environment. When one file holds two logical changes that belong in separate commits, write the first commit's version of the file and stage it without touching the working copy. For example, a README's rewrite went in its own commit and its links to new READMEs went in a second. Script the version by undoing the second change's edits on the text, then run `git hash-object -w --stdin` on it and `git update-index --cacheinfo 100644,<blob>,<path>`. After the commit, the working copy still has both changes, and the next `git add` stages the rest.
- Order the commits so that none links to a file a later commit adds. The README's first commit kept its old links to tests/CLAUDE.md and fuzz/CLAUDE.md for that reason.

- When a hook denies a command, nothing in it runs. On 29 Nov 2026 the no-comments gate denied two commands that each committed one file and then ran `git add` on the next. The following command committed under the third file's message and pushed. What it committed was the staged first file, so 2b4cd726 carries the wrong message on main. Put `git diff --cached --stat &&` at the front of every commit command, to show what the commit takes, and give each `git add` a command of its own.

Related: [[codebase/git-bash-on-windows]]
