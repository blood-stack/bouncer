# Login rescue testing while signed in

## Workflow Usage

Stay signed in to i3. From the checkout, run the preview as yourself. It uses a separate workspace
on the only 3840×2160 output. Side monitors stay usable. This is **not a lock** and takes no password.
It requires Python 3 with Tk, i3-msg, xterm and fish.

## Smoke Test

```sh
scripts/preview-login
```

## Expected Output

Click the red X, press backtick or `~` with the preview focused, or choose **Power → Shell**.
The preview disappears and a real fish terminal opens on the 4K monitor as your current user.
Type `exit` to return to the previous workspace. **Esc** and **Exit** skip the terminal.
Rerun the command for each test. A normal return exits 0.

**Simulate Freeze** stops only the preview. After about three seconds its supervisor closes it
and opens fish. If X11 itself freezes, this preview cannot recover it.

For the separate read-only host check, run `scripts/test-logged-in --plain`.
Expect `PASS logged-in checks (limited coverage)` and exit 0. A failed check exits 3.

**Keep GDM enabled.** A pass cannot predict a real freeze. The SSH listener and tty3 checks only
confirm local prerequisites. To check phone access, turn off Wi-Fi on your phone and open your usual
SSH session over mobile data. Keep it open. Leave the [sign-out and VM tests](../smoke-tests.md#host-console)
for a separate session after saving work.

## Open In Viewer

Run `nvim docs/user/login-rescue-testing.md` from the checkout. Press F8 to toggle the
github-preview.nvim window in Chrome. Press F9 to restart the preview.
