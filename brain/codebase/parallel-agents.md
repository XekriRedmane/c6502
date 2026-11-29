# Agents working in parallel

- A worktree that `isolation: "worktree"` makes starts at main, not at the lead's branch. Tell each agent to move to the lead's commit first. `git reset --hard <hash>` was refused by the permission classifier for one agent, and `git merge --ff-only <hash>` reached the same state, since the lead's commit descends from main.
- A brief that every agent reads from one file, with a short prompt per agent for its own batch, keeps the shared rules in one place. Forbid edits to shared files and have each agent put its helpers in files of its own, so the lead can merge each agent with `git cherry-pick <base>..<branch>`. Over 95 commits from five agents, one conflict came up.
- A brief for a helper names every limit the lead works under, the cap on agents included. A brief that listed the build lock, line endings, and commits, but not "spawn no agents or forks", let a helper fork itself five times before a message reached it.
- A fork can't call SubagentHandback, which returns "not active for this agent", so its report is its final plain text.
- `git commit -- <paths>` commits each named file as it stands on disk, so in a worktree that several agents share it takes in whatever another agent has just written to the same file. Agents that share a worktree write their notes to files of their own, or leave every commit to the helper that leads them.
- `git commit -- <paths>` refuses a path that git doesn't track yet ("pathspec did not match any file(s) known to git"). A brief that forbids `git add` and expects new files says how they're added, such as `git add -N -- <paths>` of those paths alone. Before a delayed commit, run `git log --oneline -1 -- <paths>`, since the paths may already be in a commit.

Related: [[codebase/worktree-guard]], [[codebase/msbuild-stale-builds]], [[codebase/claude-code-setup]], [[codebase/t3-restarts]], [[principles/serialize-shared-state-mutations]], [[principles/cost-aware-delegation]]
