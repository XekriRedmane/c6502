# Giving each commit of a series its own golden and frozen files

- A temporary environment switch per rule (`C6502_VR_STAGE` on 7 Dec 2026), read with `std::getenv` inside `#pragma warning(disable : 4996)`, lets one build stand for every commit. C:/w/vr8a0a/stage.sh then runs, for one stage, `check-golden --update` and the frozen updates from HEAD's files and the full doctest run, and saves the results. C:/w/vr8a0a/stage_commit.py builds each commit's index from them with `git hash-object -w` and `git update-index --cacheinfo`, which leaves the working copy alone ([[codebase/partial-commits]]).
- `check-captures --got` writes a record's changed arguments (`.mutated`) only when its result already matches. A record whose result and arguments both change takes two runs of the frozen update script, and only the second run's `check-frozen` comes back clean.
- C:/w/vr8a0a/update_stage_cases.py rewrites the expected output and arguments of the failing `check_stage_case` cases from a doctest log. Apply it to the final version of the test file, so that a case that passes at the stage keeps the text it has. The `check_record` cases print a different failure, which the script doesn't read.
- A stage that turns every rule on makes a further "all on" run a repeat, so the last stage's results are the final ones.
- A fix that isn't behind a switch is present at every stage. Whether it changes golden files by itself can sometimes be read from the stages' golden/tacO.txt. The naming fix in narrow_widened_arith gives names such as `%4.1.lo1.1`, none appeared at any stage, so its commit kept the golden files of the commit before it.

Related: [[codebase/golden-and-frozen-checks]], [[codebase/partial-commits]], [[codebase/long-runs-and-scratch-scripts]]
