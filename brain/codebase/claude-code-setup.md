# Claude Code setup in this repository

- A hook's `matcher` is tested against the tool's name, never the file path. Upstream brainmaxxing's `"brain/"` matcher on `PostToolUse` matched nothing, so the index hook here fires on `Write|Edit|MultiEdit` and exits early when no note was added or removed.
- The `SubagentStop` hook blocks a subagent's first stop and tells it to run `reflect`, except for the read-only types (Explore, Plan, claude-code-guide, web-fetch, statusline-setup). It doesn't make an agent reflect when the agent ends with SubagentHandback, because the agent takes no further turn after the block, so every brief tells its agent to run `reflect` before writing its report.

Related: [[codebase/t3-restarts]], [[codebase/parallel-agents]], [[principles/encode-lessons-in-structure]]
