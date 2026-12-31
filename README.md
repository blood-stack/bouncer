# bouncer

**A red-and-black X11 display manager for i3, written in Blood — and a rescue CLI that gets you back
into your desktop from a text console when the login screen breaks.**

[Try it](#first-minute) · [Recovery](#recovery-on-ubuntu) · [Checks](docs/smoke-tests.md) · [Plan](plans/bouncer.md) · [Rescue plan](plans/login-rescue.md) · [License](#license)

![Terminal showing login-rescue help, a preview of the single installed file and 16 passing tests](assets/login-rescue.png)
*`login-rescue --help`, the rescue-only install preview naming one file, and the passing stub suite —
run in a checkout, not on a live login screen.*

## Why it exists

If your login screen breaks, you still need a way back into your desktop. From a text console,
`login-rescue` inspects the current login manager, restores Ubuntu's GDM at boot or starts i3 for one
session without changing the boot default — no network, no Blood binary, no second machine. The
display manager itself is the longer project: a full GDM replacement with PAM, Xorg and session
handling, and the same rescue path built in rather than bolted on.

**Available today:** the recovery CLI and its rescue-only installer. The
[display manager](app/main.blood) is still a stub. Keep GDM installed and enabled.

## First minute

From a Linux checkout with Bash and GNU coreutils, run these as a regular user:

```sh
system/login-rescue --help
scripts/install --rescue-only --dry-run --plain
scripts/test-login-rescue
```

| Command | What to expect |
|---|---|
| `system/login-rescue --help` | The recovery surface: `status`, `i3`, `ubuntu`, plus its flags. |
| `scripts/install --rescue-only --dry-run --plain` | A preview that lists only `/usr/local/sbin/login-rescue`. |
| `scripts/test-login-rescue` | Uses a temporary filesystem and stub services; prints `PASS login-rescue 16 tests`. |

The tests cover recovery failures and duplicate desktop requests. They cannot verify your graphics
card, sound or a live SSH launch. Already signed in to i3 with the rescue command installed? Run the
[logged-in freeze check](docs/user/login-rescue-testing.md) to pause a disposable X server while your
desktop stays open.

## Recovery on Ubuntu

The script targets Ubuntu's GDM paths and needs systemd, logind and procps; starting i3 also requires
xinit, Xsession and i3. Review the [installation and console checks](docs/smoke-tests.md) before
installing. The installer accepts `--destdir DIR` to stage a copy in a trusted absolute directory
without root privileges.

| Installed command | What to expect |
|---|---|
| `login-rescue status` | Inspect the boot default, GDM, bouncer, console, SSH and desktop sessions. |
| `login-rescue i3 --dry-run` | Find an existing desktop or preview which console would start i3. |
| `login-rescue ubuntu --dry-run` | Preview the steps to restore GDM now and on future boots. |

Removing `--dry-run` applies the action. **Save work first:** Ubuntu recovery can close an active
bouncer desktop. Start local i3 as the console user without sudo; remote i3 launch on tty7 still
awaits [VM verification](plans/login-rescue.md#vm-checks).

`--plain` gives ASCII output, `--details` diagnostics, `--user NAME` selects the target account.
Exit codes are 0 for success, 2 for usage errors and 3 for operational failures.

## Tech stack and why

| Layer | Where it lives | Why |
|---|---|---|
| [POSIX shell](system/login-rescue) | `system/` | Recovery works without a Blood binary or a network connection, so it survives the failure it is meant to fix. |
| systemd and logind | `system/login-rescue` | Check the boot target, running services and existing desktop sessions before changing anything. |
| X11 and i3 | `system/` | Start a one-off desktop on the caller's virtual console through Xsession. |
| [Blood](core/types.blood) and [C](native/bouncer.h) | `core/`, `native/`, `app/` | The display-manager design separates login state from native PAM and X11 calls. `core/` is pure; `native/` is the only package with C. |

## Build and verify

The display-manager workspace gate type-checks `core`, `native` and `app` and builds `./bouncer` once
`app/main.blood` exists:

```sh
scripts/build --check     # workspace gate: exit 0 checked, 1 failed, 2 usage, 3 missing tool
scripts/build --dry-run   # show what would run, change nothing
scripts/check core/types.blood 1   # done-check for one file: check, lint, then its tests
```

The preview harness needs Xvfb:

```sh
scripts/test-preview-login   # automated input on a private 4K Xvfb display; prints PASS preview 7 exits
```

It checks that the red X, grave, tilde, Shell and stopped previews each close the window and start
fish, that Escape and Exit just dismiss, and that every case restores the original workspace. It does
not test the login service.

## Limits

- The display manager is a stub: keep GDM installed and enabled until `app/main.blood` exists.
- Host-console and VM gates, remote i3 launch on tty7, and real graphics, sound and SSH behaviour
  remain open — see [`plans/login-rescue.md`](plans/login-rescue.md) and
  [`plans/bouncer.md`](plans/bouncer.md).
- The rescue script is Ubuntu/GDM-specific; the paths it restores are Ubuntu's.

## License

This repository has no project-wide license yet. The bundled OpenMono fonts carry their own
[SIL Open Font License](assets/fonts/OpenMono-OFL.txt).
