Implement all 26 checks in the `vm` card from `plans/bouncer.md`. Preserve checks 1–21 and use
the rescue plan for checks 22–26.

Read `AGENTS.md`, the verification cards in `plans/login-rescue.md`, `docs/smoke-tests.md`,
`system/login-rescue` and `scripts/test-login-rescue`. Edit only the files owned by the `vm` card.

Write each failing check first. Use disposable Ubuntu guests and throwaway accounts. Verify the
session owner, active seat, VT, responsive desktop and boot settings. Exercise the full console
fallback if SSH cannot start i3. A launch exit code alone cannot prove a usable desktop.

The orchestrator handles downloads and VM runs after approval. Never use sudo, change host login,
operate host services, authenticate real accounts or log secrets. Do not push.

Report files, RED evidence, commands and exit codes, results for each check, the SSH outcome,
the final suite line and remaining risks. Report missing prerequisites or evidence as blocked.
Never count a skipped check as passed.
