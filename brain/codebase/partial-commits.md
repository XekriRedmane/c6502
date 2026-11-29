# Committing part of a file's changes

- `git add -p` and the other interactive flags don't work in this environment. When one file holds two logical changes that belong in separate commits, write the first commit's version of the file and stage it without touching the working copy. For example, a README's rewrite went in its own commit and its links to new READMEs went in a second. Script the version by undoing the second change's edits on the text, then run `git hash-object -w --stdin` on it and `git update-index --cacheinfo 100644,<blob>,<path>`. After the commit, the working copy still has both changes, and the next `git add` stages the rest.
- Order the commits so that none links to a file a later commit adds. The README's first commit kept its old links to tests/CLAUDE.md and fuzz/CLAUDE.md for that reason.

Related: [[codebase/git-bash-on-windows]]
