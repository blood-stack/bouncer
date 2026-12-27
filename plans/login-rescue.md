# login-rescue: always get back in

Build and verify the standalone recovery command before trying bouncer. The three cards below cover the command,
rescue-only installer and agent skill. The [main plan](bouncer.md) owns the greeter, key watcher, units and host trial.

## Goal

1. A clear red `X` on the login screen that always leads to Kevin's fish shell.
2. One command that restores the original Ubuntu login: `login-rescue ubuntu`.
3. One command that starts Kevin's i3 desktop directly, with no login screen: `login-rescue i3`.
4. A skill, so any agent asked to "fix my login" runs the same script.

The script works without bouncer. Install and prove it **before** any bouncer trial.

## What Kevin does

| Situation | Action |
|---|---|
| Login screen is wrong or stuck | Click the red `X`, or press `~`. Type the password. Now in fish |
| Whole screen is frozen | Wait. The shell opens by itself within about 6 seconds |
| Screen or keyboard is dead | Use the usual phone mosh or SSH command |
| Want the normal Ubuntu login back | `login-rescue ubuntu` |
| Want the desktop now | `login-rescue i3` |
| Unsure | `login-rescue status` |

The shell asks for Kevin's password. Without that, anyone at the keyboard would own the account.
A frozen kernel cannot be rescued by software: hold the power button, then pick the GRUB text-shell entry.

## Top row and red X

The design stays as written in `bouncer.md`, sections 3 and 4:

- The row is 40 px high and holds only the power button and, at the far right, a solid red 40 x 40 px `X`.
- `bouncer bar` draws the `X` in its own process and window, so a frozen login form cannot block it.
- The click goes to the root rescue service, not to the bouncer daemon. One click, no confirmation.
- If Xorg freezes, no program can receive a click. The rescue service sees 3 seconds of silence and opens the shell.

Added here: the text above the shell's password prompt shows both commands.

```text
Ubuntu login:  login-rescue ubuntu
i3 desktop:    login-rescue i3
```

## Measured facts

| Fact | Consequence |
|---|---|
| `display-manager.service` links to `/lib/systemd/system/gdm3.service`; `/etc/X11/default-display-manager` holds `/usr/sbin/gdm3` | These two values are "original Ubuntu" on this machine |
| No local GDM unit overrides exist | Nothing else needs restoring |
| `startx` and `xinit` are installed; `Xwrapper.config` has `allowed_users=console` | i3 can start from a text console without sudo, but not from SSH |
| `~/.xinitrc` never starts a window manager | Pass the client to `startx` explicitly; do not rely on that file |
| `/etc/X11/Xsession` is executable and belongs to x11-common | It works without GDM and bouncer |
| No vetted skill or script covers login recovery | No duplicate is created |

## Script contract

Source: `system/login-rescue` in this repository. Installed as `/usr/local/sbin/login-rescue`, owner root, mode 0755.
POSIX `sh`. It never calls the Blood binary, needs no network, and does not use fish, Node or Python.

```text
login-rescue status             show the login manager, boot default, GDM, i3 session, tty and SSH state
login-rescue ubuntu [--dry-run] restore GDM now and for every boot
login-rescue i3 [--dry-run]     start Kevin's i3 desktop now
login-rescue --help
```

Exit codes: 0 success, 2 usage, 3 failure. Commands run through `sudo` only where root is needed, so the user types no
`sudo`. `--user NAME` overrides the caller, or `SUDO_USER` under sudo. Use `--plain` for ASCII or `--details`
for command diagnostics. The host needs systemd, logind and procps. The i3 paths also need xinit, Xsession and i3.

### `ubuntu`

Each step runs even if an earlier one fails. The script reports every failure at the end and exits 3.

1. Unmask `gdm.service` if it is masked.
2. Point `/etc/systemd/system/display-manager.service` at `/lib/systemd/system/gdm3.service`.
3. Write `/usr/sbin/gdm3` to `/etc/X11/default-display-manager`.
4. Set the default target to `graphical.target`, then run `systemctl daemon-reload`.
5. Stop `bouncer.service` if it exists. Wait 3 seconds, then use SIGKILL on that unit only.
6. Remove `/run/bouncer-shell`.
7. Stop a `login-rescue-i3` unit if one is running.
8. Start `gdm.service`. Wait up to 15 seconds for it to be active.
9. Stop the `bouncer-deadman` timer, but **only if step 8 succeeded**.

If `/usr/sbin/gdm3` is missing, print `sudo apt install --reinstall gdm3` and exit 3 without stopping anything.
If GDM is already active and is the boot default, change nothing and exit 0. Kevin's desktop stays open.
Otherwise the command warns that a bouncer desktop session will close, waits 3 seconds, then continues.

### `i3`

1. If the user already has an active graphical session, print how to reach it and exit 0. Never start a second one.
2. **On a text console:** run `startx /etc/X11/Xsession i3 -- vtN -keeptty`, where N is the current console. No sudo.
3. **Over SSH:** stop bouncer or GDM if its login screen is showing, then start a transient `login-rescue-i3` unit on
   tty7 with `systemd-run`, `User=NAME`, `PAMName=login` and `TTYPath=/dev/tty7`. It runs the same `startx` command.
   This needs sudo.
4. When i3 exits, the console returns to the shell. The boot default never changes.

The console caller must be the target user. Both paths refuse root desktops. The command checks logind and
`xinit`, since a desktop started on a console can still appear as a text session. SSH checks again after sudo
authentication and stops only a confirmed greeter. An incomplete session inventory blocks the launch.

`i3` affects only the current boot. Signing in without a password at every boot is not included, because anyone who
turns the PC on would then be in the account.

## Changes to `bouncer.md` when this is built

- `bouncer-ctl revert` becomes a call to `/usr/local/sbin/login-rescue ubuntu`. One implementation, not two.
- `bouncer-revert.service` and the 5-minute timer call the same script.
- `bouncer-ctl trial` also refuses to start unless `login-rescue` is installed and owned by root.
- `scripts/install --rescue-only` installs just this script.

## Skill contract

Path: `/home/kevin/linux-config/dot_agents/skills/login-rescue/SKILL.md`, under 40 lines.

- Description: `Use when the login screen, GDM, bouncer or the desktop session is broken, frozen or missing, or when asked
  to revert to the Ubuntu login or start i3 directly: runs login-rescue.`
- Body: run `login-rescue status` first, choose `ubuntu` or `i3`, check the result, and never edit PAM, GDM or GRUB files
  by hand. Ask before running `ubuntu` while a bouncer desktop is open, because that closes it.
- It passes through the `skill-audit` gate. The verdict goes in `docs/skill-admissions.md` and `vetted-skills.md` in the
  same commit. Other sessions have uncommitted files in that checkout, so commit by exact path.

## Cards

| Card | Files | After | Done-check | Commit |
|---|---|---|---|---|
| `login-rescue` | `system/login-rescue`, `scripts/test-login-rescue` | none | `scripts/test-login-rescue` prints `PASS login-rescue 16 tests` | `feat(rescue): add login-rescue command` |
| `login-rescue-install` | `scripts/install`, `plans/bouncer.md` | `login-rescue` | `scripts/install --rescue-only --dry-run` lists one file and exits 0 | `feat(install): support rescue-only install` |
| `login-rescue-skill` | linux-config: the skill, `docs/skill-admissions.md`, `vetted-skills.md` | `login-rescue` | `python3 -m unittest discover -s tests -p test_skill_admissions.py` | `feat(skills): add login-rescue` |

`scripts/install` moves from the `rescue` card to `login-rescue-install`; the `rescue` card then extends it.

### Tests, written first

The test script uses a temporary root and stub `systemctl`, `systemd-run`, `startx`, `sudo` and `loginctl` commands. It
never touches the real login.

1. `--help` exits 0. 2. An unknown command exits 2. 3. `status` changes nothing. 4. `--dry-run` changes nothing.
5. `ubuntu` restores both boot values from bouncer. 6. It repairs a missing symlink. 7. It unmasks GDM.
8. It continues after a failed step and exits 3. 9. It keeps the timer when GDM fails to start.
10. It changes nothing when GDM is already in charge. 11. It refuses when gdm3 is missing. 12. A second run is safe.
13. `i3` uses the current console number. 14. `i3` over SSH uses the transient unit. 15. `i3` refuses a second desktop.
16. `i3` leaves the boot default unchanged.

## Order

1. [x] Kevin requested execution of the three cards on 2026-12-27. Installation and live checks stay separate.
2. [ ] Build `login-rescue` and its tests, then the install option and the skill.
3. [ ] **Ask user, sudo:** `sudo scripts/install --rescue-only`.
4. [ ] Run `login-rescue status` and `login-rescue ubuntu` under GDM. The second must report that nothing changed.
5. [ ] **Kevin, after saving work:** sign out of i3. On Ctrl+Alt+F3, sign in and run `login-rescue i3`. Check all three
   monitors and sound, then exit i3 and confirm that the shell returns.
6. [ ] Test both commands in the VM with bouncer as the boot default, including from SSH.
7. [ ] Only then continue to the bouncer host trial.

## Progress and review

- Started from clean bouncer `f20ce02` with no remote. Preserve all unrelated linux-config changes in its shared
  checkout. Use isolated Astra medium workers for the command, installer and skill.
- [x] Command. The first `scripts/test-login-rescue` run exited 2 because `system/login-rescue` did not exist.
  With the command present it printed `PASS login-rescue 16 tests` from both Bash and fish (exit 0).
  `sh -n` on each script, `shellcheck system/login-rescue scripts/test-login-rescue` and
  `scripts/build --check` passed. Only the test copy redirects paths. Stubs cover a login during sudo,
  a hung stop, a failed GDM start and an accepted start that never becomes active.
- [ ] Installer. Check the one-file dry run, isolated destination, permissions and invalid arguments.
- [ ] Skill. Run the admission suite and compare routing before and after. At linux-config `3e534a51`, seven
  tests already fail on ledger size and missing cases. Preserve existing decisions and expectations.
- Rollback before installation is a source revert. After installation, keep the rescue command available until
  GDM is active and the normal boot settings are verified. Do not start a bouncer trial during these cards.

## Unverified

- `startx` with NVIDIA from a text console on this PC. Step 5 proves it.
- The SSH form of `i3`: a `PAMName=login` unit must get an active `seat0` session. The VM test decides. If it fails, SSH
  prints the console instructions instead, and `login-rescue ubuntu` still works remotely.
- Whether sound and device access match a GDM session.
