# bouncer agent notes

- bouncer runs as root and controls login. Never run sudo, start or enable a unit, or touch `/etc`, `/usr` or `/var`
  from a card. Never authenticate a real account in a test.
- Toolchain: Blood 0.0.23 in `~/.blood/bin`. Reference checkout: `/home/kevin/coding/blood/official/blood-code`.
- `core/` is pure (`caps: []`). `native/` is the only package with C. `app/` joins them.
- Contract files change only through the orchestrator: `core/types.blood`, `native/bouncer.h`, every `package.blood`,
  and the `extern service` signatures in `native/*.blood`.
- `Vec<str>` cannot cross the C ABI. Pass argument lists as one `[u8]` block of NUL-terminated strings.
- Done-check: `scripts/check FILE.blood MIN_TESTS`. Workspace gate: `scripts/build --check`.
- Never print or log a password, a `Request`, an answer frame or an X cookie.
- Tests write only in `std.r#test.TempDir`. Copy no code from GPL display managers.
- The rescue path (`system/`) must never depend on the Blood binary.
- Never write Kevin's public IP address into this repository.
- Design and cards: `plans/bouncer.md`. Worker prompt: `prompts/bouncer-card.md`. Only the orchestrator pushes.
