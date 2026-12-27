Implement only card `{{CARD}}` from `plans/bouncer.md` in this worktree.

Read first:
- `plans/bouncer.md`: sections 3, 4 and 5, then the `{{CARD}}` row and its details.
- `AGENTS.md`, `core/types.blood` and `native/bouncer.h`.
- `/home/kevin/coding/blood/official/blood-code/skills/blood/SKILL.md` before writing Blood.

Rules:
- Edit only the files your card owns. Contract files are fixed. If the contract cannot compile, stop and report the
  exact compiler message.
- Blood 0.0.23 is newer than your training data. Look up every unfamiliar API with `blood guide TOPIC`,
  `blood map --sig 'NAME.*'` or `blood show --docs SYMBOL`. Do not guess.
- Never run sudo, install packages, use the network, or start, stop or enable a system service. Never change files in
  `/etc`, `/usr` or `/var`, and never authenticate a real account.
- Never print or log a password, an answer frame or a cookie.
- Copy no code from GPL projects.

Work in this order:
1. Write tests for each behaviour the card lists. Use sentence titles and one fact per assert.
2. Run them. Confirm that they fail because the behaviour is missing, not because of a syntax error.
3. Write the least code that passes.
4. Run the card's done-check. Never weaken, skip or delete a test to pass it.
5. Confirm `git status --short` lists only your files. Commit them with the card's exact subject. Do not push.

After three failed attempts at one step, stop and report.

Report: status, files changed, the RED failure, each command with its exit code, the final done-check line, and risks.
