# Login rescue checks

Check the installer without changing login. After separate approval, verify the installed command under GDM and on a text console. Finish the VM checks before any host trial.

## Checkout

**Action** Run `scripts/install --rescue-only --dry-run` and `scripts/test-login-rescue` from the checkout without sudo.

**Expected** The preview names only `/usr/local/sbin/login-rescue`. The suite prints `PASS login-rescue 16 tests`. It uses temporary files and stub services.

## Installed command

**Action** With approval, run `sudo scripts/install --rescue-only`. Check `login-rescue status` and `login-rescue ubuntu --dry-run` while GDM is active and the boot default. Only run `login-rescue ubuntu` if the preview says nothing will change.

**Expected** The executable belongs to root and has mode 0755. GDM stays active. Both Ubuntu calls report that nothing changed. If the preview proposes changes, stop and investigate before risking an open desktop.

## Console and VM

**Action** After saving work, sign out. Sign in on Ctrl+Alt+F3 and run `login-rescue i3`. Check each monitor and audio. Exit i3.

**Expected** The existing console returns to the shell and the boot default stays unchanged.

**Action** In the VM with bouncer as default, test both commands locally and over SSH. Check the active seat, tty7, session ownership and the GDM failure case. Follow the [trial gates](../plans/login-rescue.md#order).

**Expected** An existing desktop survives a second i3 request. The SSH launch gets a usable desktop on tty7. Ubuntu recovery restores GDM at boot and leaves the timer armed if GDM fails to start.
