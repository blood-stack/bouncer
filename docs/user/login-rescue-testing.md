# Login rescue testing while signed in

## Workflow Usage

Stay in your current i3 session. Open a terminal in the bouncer checkout and run the check as yourself.
It pauses a separate, disposable X server for one second. Your desktop stays open. No sudo or logout.

## Smoke Test

```sh
scripts/test-logged-in --plain
```

## Expected Output

Look for your current desktop shortcut, then these results and exit status 0.

```text
PASS login-rescue 16 tests
UNTESTED: real freeze recovery, console login, phone access, GRUB and live GDM restore.
UNAVAILABLE: bouncer red X, SHELL menu, rescue keys, watchdog and rollback timer.
PASS logged-in checks (limited coverage)
```

The isolated display must time out and respond again. The real desktop must answer before and after,
with the same login state. The recovery tests use fake services. A failure exits 3. Stop there.

**Keep GDM enabled.** A pass cannot predict a real freeze. The SSH listener and tty3 checks only
confirm local prerequisites. To check phone access, turn off Wi-Fi on your phone and open your usual
SSH session over mobile data. Keep it open. Leave the [sign-out and VM tests](../smoke-tests.md#host-console)
for a separate session after saving work.

## Open In Viewer

Run `nvim docs/user/login-rescue-testing.md` from the checkout. Press F8 to toggle the
github-preview.nvim window in Chrome. Press F9 to restart the preview.
