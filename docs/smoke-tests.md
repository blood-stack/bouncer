# Login rescue checks

Check the installer without changing login. After separate approval, verify the installed command under GDM and on a text console. Finish the VM checks before any host trial.

## Checkout

**Action** Run `scripts/install --rescue-only --dry-run` and `scripts/test-login-rescue` from the checkout without sudo.

**Expected** The preview names only `/usr/local/sbin/login-rescue`. The suite prints `PASS login-rescue 16 tests`. It uses temporary files and stub services.

## Installed command

**Action** With approval, run `sudo scripts/install --rescue-only`. Check `login-rescue status` and `login-rescue ubuntu --dry-run` while GDM is active and the boot default. Only run `login-rescue ubuntu` if the preview says nothing will change.

**Expected** The executable belongs to root and has mode 0755. GDM stays active. Both Ubuntu calls report that nothing changed. If the preview proposes changes, stop and investigate before risking an open desktop.

## While signed in

**Action** Run `scripts/test-preview-login` for automated input on a private 4K Xvfb display with
i3, xdotool, xterm, Python 3 with Tk and fish. For a visible run use [the preview](user/login-rescue-testing.md).

**Expected** The red X, grave, tilde, Shell and stopped UI each close the window and start fish.
Escape and Exit just dismiss the preview. Every case restores the original workspace.
The automated run prints `PASS preview 7 exits` and exits 0. This does not test the login service.

**Action** From an i3 terminal, run [the logged-in check](user/login-rescue-testing.md) with
`scripts/test-logged-in`. It needs the matching installed rescue script, Xvfb, xauth, xset and i3-msg.

**Expected** Only the disposable X server pauses. The probe times out, then succeeds after resume.
Both host previews are safe, tty3 and SSH prerequisites are present, all 16 stub tests pass and the
desktop still responds. Expect `PASS logged-in checks (limited coverage)` and exit 0.
The host console and VM gates remain open.

## Host console

**Action** Kevin saves work and signs out of i3. Press Ctrl+Alt+F3, sign in to fish and run
`login-rescue status --plain`. Note the login manager and boot default. Run `login-rescue i3 --dry-run --plain`.

**Expected** GDM is active and the boot default. The preview says `Would start i3 on tty3`. Stop if either
check fails or the preview points to an existing desktop. A preview cannot verify the displays.

**Action** On tty3, run `login-rescue i3` without sudo. Use each display, check the primary orientation and
play audio. Exit i3. In fish, run `echo $status` immediately, then `login-rescue status --plain` again.

**Expected** All three monitors work, the primary is portrait and sound is audible. The same fish shell returns
on tty3 with exit code 0. The manager link, GDM executable and `graphical.target` match the first report.
Record the observations in [rescue-console](../plans/login-rescue.md#rescue-console). On failure, keep GDM as
the default and stop before any host trial.

## VM recovery

**Action** After the `vm` harness exists and Kevin approves downloads and execution, the orchestrator runs
`scripts/vm prepare` followed by `scripts/vm run`. Use disposable guests with bouncer as the boot default.
Follow [checks 22–26](../plans/login-rescue.md#vm-checks) and keep the original SSH connection open until reboot.

**Expected** Console i3 returns to its shell. A repeated request preserves the same responsive desktop.
Neither changes the boot default. Record one of the [SSH outcomes](../plans/login-rescue.md#ssh-outcomes).

- **Direct launch** — the intended non-root user controls responsive i3 on active `seat0`, tty7.
- **Console fallback** — an attempted SSH launch gives working tty3 instructions. No conflicting desktop or
  stranded unit remains. SSH stays usable through console launch and exit, then restores GDM remotely.

**Action** Test `login-rescue ubuntu` from the console and SSH on separate overlays. Reboot each guest.
On another overlay, force GDM startup to fail with the recovery timer armed.

**Expected** Both successful runs restore GDM immediately and after reboot. The failed run exits 3 with
the timer still armed. Only a complete suite exits 0 with `PASS vm 26 checks`. Keep the
[host trial blocked](../plans/login-rescue.md#order) if either the host or VM results are missing.
