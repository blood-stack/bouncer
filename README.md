# bouncer

An experimental X11 display manager in Blood for i3, with a standalone Ubuntu recovery tool.

If your login screen breaks, you still need a way back into your desktop. From a text console,
`login-rescue` lets you inspect the current login manager, restore Ubuntu's GDM at boot or
start i3 for one session without changing the boot default.

**Available today:** the recovery CLI and its rescue-only installer. The [display manager](app/main.blood)
is still a stub. Keep GDM installed and enabled.

![Terminal showing login-rescue help, a preview of the single installed file and 16 passing tests](assets/login-rescue.png)

## Tech stack and why

| Layer | Purpose |
| --- | --- |
| [POSIX shell](system/login-rescue) | Recovery works without a Blood binary or a network connection. |
| systemd and logind | Check the boot target, running services and existing desktop sessions before making changes. |
| X11 and i3 | Start a one-off desktop on the caller's virtual console through Xsession. |
| [Blood](core/types.blood) and [C](native/bouncer.h) | The display manager design separates login state from native PAM and X11 calls. |

## Try it without changing login

From a Linux checkout with Bash and GNU coreutils, run these commands as a regular user.

```sh
system/login-rescue --help
scripts/install --rescue-only --dry-run --plain
scripts/test-login-rescue
```

The preview lists only `/usr/local/sbin/login-rescue`. The tests use a temporary filesystem
and stub services. They cover recovery failures and duplicate desktop requests. They cannot
verify your graphics card, sound or a live SSH launch.

Already signed in to i3 with the rescue command installed? Run the
[logged-in freeze check](docs/user/login-rescue-testing.md) to pause a disposable X server while
your desktop stays open.

## Recovery on Ubuntu

The script targets Ubuntu's GDM paths and needs systemd, logind and procps. Starting i3 also
requires xinit, Xsession and i3. Review the [installation and console checks](docs/smoke-tests.md)
before installing. The installer accepts `--destdir DIR` to stage a copy in a trusted absolute
directory without root privileges.

| Installed command | What to expect |
| --- | --- |
| `login-rescue status` | Inspect the boot default, GDM, bouncer, console, SSH and desktop sessions. |
| `login-rescue i3 --dry-run` | Find an existing desktop or preview which console would start i3. |
| `login-rescue ubuntu --dry-run` | Preview the steps to restore GDM now and on future boots. |

Removing `--dry-run` applies the action. **Save work first.** Ubuntu recovery can close an
active bouncer desktop. Start local i3 as the console user without sudo. Remote i3 launch
on tty7 still awaits [VM verification](plans/login-rescue.md#vm-checks).

Use `--plain` for ASCII output, `--details` for diagnostics and `--user NAME` to select the
target account. Exit codes are 0 for success, 2 for usage errors and 3 for operational failures.

## License

This repository has no project-wide license yet. The bundled OpenMono fonts carry their
own [SIL Open Font License](assets/fonts/OpenMono-OFL.txt).
