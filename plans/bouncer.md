# bouncer: a red/black display manager in Blood

Approved 2026-12-27. Worker prompt: `prompts/bouncer-card.md`. Launching workers, and every `sudo` step, needs
separate approval.
Login recovery commands: [login-rescue.md](login-rescue.md), to install and prove before any host trial.

## 1. Context

Kevin wants the Ubuntu login screen in the screenshot rebuilt in Blood with bloodstack's minimal red/black look.
Decisions from the user:

- **Full display manager.** It replaces GDM: root daemon, PAM, Xorg, session.
- **Real account creation**, including the "Create a local password" step.
- **Power menu.** No clock, session picker, network, volume or accessibility icons.
- **Session is always i3.**
- **Rescue is mandatory.** A `SHELL` item in the greeter menu, a console key, a rescue key that works without Xorg or
  bouncer, SSH, a GRUB text-shell entry, and a one-command return to GDM.

## 2. Measured facts (2026-12-27)

| Fact | Consequence |
|---|---|
| Ubuntu 24.04, systemd 255, GDM 46.2. `display-manager.service` links to `gdm3.service` | Switching the boot default means changing one symlink, plus `/etc/X11/default-display-manager` |
| Kevin's i3 X11 session is on **tty2** today | Ctrl+Alt+F2 shows i3 now, not a shell. bouncer must own only tty1 so tty2 becomes free |
| `kernel.sysrq` is 176, so Alt+SysRq+R (take the keyboard back from Xorg) is disabled | A hung Xorg can block Ctrl+Alt+F2. A separate root key watcher is needed |
| GRUB shows its menu for 5 seconds; three kernels are installed | A text-shell boot entry is reachable without editing a command line |
| tty login uses `/etc/pam.d/login`, not the GDM or bouncer files | A mistake in bouncer's PAM files cannot break the text login |
| `ssh` and `tailscaled` are enabled system services. This boot, sshd listened on ports 22 and 22229 at 9.9 s; the desktop login came at 22.6 s | Phone SSH already works before anyone signs in |
| `mosh-server` is installed; `ufw` is disabled; Ethernet and Wi-Fi are system connections with autoconnect; `/home` is not encrypted; Kevin's user manager lingers | Nothing the phone needs depends on a desktop login |
| GTX 1070; three monitors, primary DP-2 is portrait 2160x3840 | Draw on the RandR primary, fill the others; scale the panel. A VM cannot prove NVIDIA behaviour |
| `/etc/X11/Xsession` exists; `/etc/gdm3/Xsession` belongs to gdm3 | Launch through the x11-common file |
| Login shell is fish; no `~/.xprofile` or `~/.xsession` | The session wrapper runs in `/bin/sh` and sources `/etc/profile` and `~/.profile` |
| `pam_pwquality` is in `common-password`; authd is not installed | bouncer implements its own creation flow; it does not integrate authd |
| cairo 1.18.0, X11 1.8.7, freetype 26.1.20, PAM headers and clang-19 are installed | No package installs are needed to build |
| OpenMono `kinky-400` and `cond-500` woff2 files cover all printable ASCII; OpenMono is not installed system-wide | Convert both to TTF and bundle them with their OFL licence |
| Installed Blood is 0.0.23; newest sibling `bmux` pins 0.0.23 | Pin 0.0.23. `blood-rewrite` still says 0.0.22 |
| The Blood checkout is `/home/kevin/coding/blood/official/blood-code` | The path in `blood-rewrite` and in bmux's prompt is dead; do not copy it |
| `qemu-system-x86_64`, `xorriso`, `xdotool`, Xephyr, Xvfb and `/dev/kvm` are present | Full login is tested in a VM before the host is touched |

### Prior art

| Project | Licence | Use |
|---|---|---|
| ubuntu/lightdm | GPL-3.0 | Behaviour reference only: root Xorg, separate greeter user. Copy no code |
| javalsai/lidm | GPL-3.0 | Behaviour reference for a small C display manager. Copy no code |
| gsingh93/display-manager | MIT | Small PAM and X launch example |
| `burst/x11.blood`, `bitty/native` | Own | X11 binding and C boundary patterns |
| `bmux/scripts/{check,cc,card,build}` | Own | Gate and launch scripts to adapt |

## 3. Design

### Processes

```text
systemd bouncer.service
  bouncer daemon            root, owns tty1, no drawing, never parses font or image data
    Xorg :N vt1             root, fresh server for each greeter and each session
    bouncer bar             system user "bouncer", owns only the red X window, no login code
    bouncer greet           system user "bouncer", draws, talks frames on fd 3
    bouncer worker MODE     root, one process per attempt, the only PAM caller
      sh xsession -> i3     the logged-in user
```

- The daemon proxies frames between greeter and worker and checks each one against its phase.
- After a successful login the daemon stops the greeter and its Xorg, starts a new Xorg with a new cookie, then
  tells the worker to open the PAM session. When i3 exits, the worker closes the session and the greeter returns.
- A greeter or Xorg crash restarts that phase. The third crash inside 60 seconds makes the daemon exit 1.
- The daemon also exits 1 if the greeter does not send `Hello` within 20 seconds of Xorg starting.
- The daemon exits 0 only on SIGTERM.

### Screen

| Item | Value |
|---|---|
| Ground / surface / rule | `#0a0a0a` / `#131211` / `#343230` |
| Red / red text / ink / body | `#ea2a43` / `#ff4258` / `#f4f2ee` / `#a8a5a0` |
| Type | OpenMono Kinky 400 for text, OpenMono Cond 500 uppercase for the wordmark |
| Shape | 2 px corners, no shadow, no gradient, no animation |

Base geometry in logical pixels, centred on the primary monitor. `scale = clamp(min(w,h)/1080, 1, 3)`, rounded down
to a multiple of 0.25.

- Avatar: 156 px circle, surface fill, rule stroke, head and shoulders in ink. Name below it in ink.
- Field: 340 x 40 px, surface fill, 2 px red border, block cursor in red, placeholder in body colour.
- Back button: 34 px, left of the field with a 12 px gap. Reveal eye: 34 px target inside the right end.
- Message line: 16 px below the field. Errors use red text; information uses body colour.
- `CREATE ACCOUNT` text button: 56 px below the field, on the sign-in screen only.
- Brand: bloodstack drop mark and the word `BOUNCER`, 96 px above the bottom edge. No Ubuntu logo.
- **Top row:** 40 px high, ground colour, 1 px rule below. Far right: a solid red 40 x 40 px button with a bold ink `X`,
  always visible and never covered. The power button sits to its left. Nothing else is in the row.
- Power button: opens `SHELL`, `SUSPEND`, `RESTART`, `POWER OFF`. `SHELL` is always first.
- Always visible, bottom right, in ink: `PRESS ~ FOR SHELL`.
- Tab and Shift+Tab reach every control, Enter activates, Escape goes back. Focus has a 2 px ink outline.

### Account creation

Anyone at the keyboard could otherwise create an account, so creation requires an administrator first.

1. `CREATE ACCOUNT` asks for an administrator name and password. PAM must accept them **and** the account must be in
   group `sudo`.
2. Username: `^[a-z][a-z0-9_-]{0,31}$`. Refuse it if the name or `/home/NAME` exists.
3. "Create a local password": 8 to 256 bytes, no NUL, CR or LF, and not containing the username, `~` or a backtick. Then confirm it.
4. The daemon runs `/usr/sbin/useradd -m -U -s /bin/bash -- NAME`, then sends `NAME:PASSWORD\n` to
   `/usr/sbin/chpasswd` on stdin. The password never appears in argv, environment, logs or files.
5. If `chpasswd` fails, run `/usr/sbin/userdel -r -- NAME`. This is safe because step 2 proved that neither the
   account nor its home existed.
6. The new account is not an administrator. The greeter returns to sign-in with that name selected.

The administrator approval covers one creation attempt and expires after 120 seconds.

### Security rules

- Frames are at most 4096 bytes. A malformed or out-of-phase frame ends the greeter; it never reaches PAM.
- Password buffers are fixed-size, `mlock`ed and cleared with `explicit_bzero`. Core dumps are disabled.
- Failures show `Sign-in failed`, never whether the username exists.
- Root sign-in is refused by the PAM file. Xorg runs with `-nolisten tcp` and a 16-byte `getrandom` cookie.
- Children start with a clean environment and close every descriptor except the ones listed for them.

## 4. Rescue design

Local rescue opens a password-protected text login. After signing in, use `login-rescue status` to check the machine,
`login-rescue ubuntu` to restore GDM or `login-rescue i3` to start i3 for this boot only. Automatic revert restores GDM
without opening a shell. The standalone script works without Blood or a network.

| Layer | How | Still works when |
|---|---|---|
| **0. One key** | Press **`~`** once on the login screen | Anything on the login screen is broken or frozen, including Xorg and the daemon |
| **0. Red X** | Click the red `X`, top right of the login screen | The greeter or the daemon is broken or frozen |
| **0. Automatic** | Nothing. The shell opens by itself after 3 seconds of freeze | Xorg, the greeter or the bar stops responding |
| 1. Menu | Power button, then `SHELL` | Sign-in is broken but the greeter runs |
| 2. Console key | Ctrl+Alt+F2 | The greeter or i3 is broken but Xorg responds |
| 3. Rescue key | Hold **Ctrl+Alt+Backspace** for 3 seconds | Xorg, the greeter or the daemon hangs |
| 4. Phone | mosh or SSH on port 22229, at any time | The screen or keyboard is dead, or nobody is signed in |
| 5. Automatic revert | 5-minute trial timer; `OnFailure=` on a daemon crash | Kevin can do nothing |
| 6. GRUB | Choose `Ubuntu text shell (bouncer rescue)` | The graphical boot is broken |

- **Red X.** `bouncer bar` is a separate process with its own small X window, raised again whenever something covers it.
  A click sends one byte to `/run/bouncer-rescue.sock`, owned by the root rescue service, not by the daemon. That
  service runs `bouncer-ctl shell`: the login screen closes and tty2 opens. No confirmation. The socket accepts only
  the `bouncer` user and three one-byte messages: `x` exit, `b` bar alive, `g` greeter alive.
- **Freeze watchdog.** A frozen Xorg cannot deliver any click. So the bar and the greeter each complete an `XSync` round
  trip and send their byte every second. If either is silent for 3 seconds while the login phase shows on tty1, the
  rescue service runs `bouncer-ctl shell` itself. The first bytes must arrive within 20 seconds of the login phase
  starting. Time uses the monotonic clock, so suspend does not trigger it.
- **What opens.** tty2 has Kevin's name already filled in and asks only for his password, then starts his normal fish
  login shell. A `getty@tty2` drop-in runs `agetty --skip-login --login-options kevin`; `scripts/install --rescue-user`
  sets the name. Show these two lines above the password prompt:

  ```text
  Ubuntu login:  login-rescue ubuntu
  i3 desktop:    login-rescue i3
  ```

- **`~` key.** `bouncer-rescue-key.service` reads the keyboard directly, so the press never depends on
  the greeter, Xorg or the daemon. One press of the grave/tilde key, with or without Shift, does this:
  1. Start `getty@tty2` and request a switch to tty2, with a 1-second limit.
  2. Read `/sys/class/tty/tty0/active`. If it says `tty2`, stop here; the greeter keeps running on tty1.
  3. Otherwise treat the screen as frozen: run `bouncer-ctl shell`, which kills bouncer and Xorg, then switches.
  The target is a text login within 5 seconds of the press, even when frozen.
- The key acts only while bouncer is active, tty1 is showing and `/run/bouncer/phase` is not `session`. A missing or
  unreadable phase file counts as the login screen. In i3 and in the text shell, `~` types normally.
- The daemon writes `login` to the phase file before it starts Xorg. It writes `session` only once i3 has started.
- `~` and the backtick are therefore reserved on the login screen. The greeter ignores both. A password containing
  either one cannot be typed there, only in the text login, so account creation refuses them.
- `bouncer.service` has `Requires=` and `After=bouncer-rescue-key.service`: no login screen appears without the key.
  The watcher runs with `OOMScoreAdjust=-1000` and `Nice=-10`.
- **Layer 1** asks the daemon to start `getty@tty2` and switch to it. Nothing closes. Ctrl+Alt+F1 returns.
- **Layer 3** covers a frozen i3 session, where `~` must stay a normal key. It is the same service: a small Python standard-library script that reads `/dev/input/event*`
  directly, below Xorg. It runs `bouncer-ctl shell`, which kills bouncer and its Xorg, resets the console, starts
  `getty@tty2` and switches to it. It **ends the desktop session**. It has no link to the Blood binary, uses
  `Restart=always`, picks up replugged keyboards, never logs keys, and does nothing while GDM is active.
- **Layer 4** needs no server change. Kevin's existing phone command gives a shell at the login screen:
  `mosh --server="mosh-server new -p 60000:60030" --ssh="ssh -p 22229" kevin@HOME_IP`. If mosh's UDP ports fail, use
  `ssh -p 22229 kevin@HOME_IP`; if the home address changed, use the Tailscale name. Keep the real address out of the
  repository. bouncer must protect this path:
  - No bouncer unit orders, conflicts with, stops or restarts `ssh`, `tailscaled`, the network or `user@1000`.
  - `shell` stops only bouncer. `revert` may also stop `login-rescue-i3`. Both preserve the phone session.
  - bouncer never suspends the machine by itself. The `SUSPEND` menu item does cut off the phone, so it asks
    `Phone access stops. Suspend?` first. `POWER OFF` asks the same way.
- **Layer 6** is `/etc/grub.d/42_bouncer_rescue`: the current kernel with
  `systemd.unit=multi-user.target nomodeset`. It starts no display manager and avoids the NVIDIA display driver path.
  SSH still starts. `login-rescue ubuntu` followed by a reboot returns to GDM.
- A reboot during a trial starts GDM, because a trial never changes the boot default.
- Honest limit: no software helps if the kernel is frozen. Then hold the power button and use layer 6. Ubuntu's own
  recovery entries stay in GRUB as well.
- The console key is Ctrl+Alt+**F2**. Plain Ctrl+Alt+2 is not a Linux console key, so the greeter handles it too
  and asks the daemon to switch. Inside i3, use F2.
- `bouncer.service` has `Conflicts=gdm.service`, `After=gdm.service` and `Wants=getty@tty2.service`. GDM and its
  current tty2 session are untouched until a trial starts.
- `bouncer-revert.service` has `ConditionPathExists=!/run/bouncer-shell`, so the forced kill does not start GDM over
  the text login. `trial` and `login-rescue ubuntu` clear that file. Both the service and the five-minute
  `bouncer-deadman` timer run `/usr/local/sbin/login-rescue ubuntu` directly. The timer bypasses the service
  condition so it still works from a rescue shell.
- `Restart=no`: any daemon failure goes straight to GDM instead of looping.

`/usr/local/sbin/bouncer-ctl` is a root-owned POSIX shell script that never calls the Blood binary:

| Command | Behaviour |
|---|---|
| `status` | Active display manager, boot default, timer, tty2 and SSH state. Needs no root |
| `trial [MINUTES]` | Default 5, range 2 to 30. Refuses unless `ssh` and `bouncer-rescue-key` are active, sshd listens on 22229, `mosh-server` exists, the GRUB entry exists in `/boot/grub/grub.cfg`, `/usr/local/sbin/login-rescue` is a root-owned executable, GDM is installed and the PAM files exist. Arms `bouncer-deadman` with `systemd-run --on-active`, verifies that the timer is active, then runs `systemctl start --no-block bouncer`. **This ends the current desktop session** |
| `keep` | Refuses unless bouncer is active. Stops the timer and writes `/var/lib/bouncer/trial-passed` with the binary's SHA-256 |
| `enable` | Refuses unless that hash matches the installed binary. Points both boot-default values at bouncer |
| `shell` | Creates `/run/bouncer-shell`, sends SIGKILL to the bouncer unit and its Xorg, starts `getty@tty2` and switches to it. Leaves the trial timer armed |
| `revert` | Executes `/usr/local/sbin/login-rescue ubuntu`. Restores Ubuntu’s gdm3 defaults. Only disarms the timer once GDM is active |

## 5. Contract

The orchestrator commits these before any worker starts. Workers do not change them.

### Layout

```text
workspace.blood        toolchain "0.0.23"; members core, native, app
core/   bouncercore    caps: []; types wire accounts flow layout session seat
native/ bouncernative  the only FFI: pam.c sys.c draw.c, header bouncer.h
app/    bouncer        entry bouncer.main; greet bar worker daemon main
system/                bouncer.service bouncer-revert.service bouncer-rescue-key.service rescue-key.py
                       42_bouncer_rescue pam/ xsession bouncer-ctl login-rescue
assets/fonts/          two TTF files and OpenMono-OFL.txt
scripts/               check cc build card install test-login-rescue test-rescue vm
```

### `core/types.blood`

```blood
namespace bouncercore

@derive(Copy, Eq, std.Show)
pub enum Power { Suspend, Restart, Off }

@derive(Eq, std.Show)
pub enum Request {
    Hello,
    Begin { user: str },
    Answer { text: str },
    Cancel,
    AdminBegin { user: str },
    Create { user: str, password: str },
    PowerAct { action: Power },
    Console,
}

@derive(Eq, std.Show)
pub enum Reply {
    Users { names: Vec<str> },
    Prompt { secret: bool, text: str },
    Info { text: str },
    Failed { text: str },
    Accepted,
    AdminAccepted,
    Created { user: str },
}

@derive(Copy, Eq, std.Show)
pub struct Rect { x: i32, y: i32, w: i32, h: i32 }

@derive(Copy, Eq, std.Show)
pub enum Control { Field, Eye, Back, CreateAccount, PowerButton, ShellItem, PowerItem { action: Power }, None }
```

Because `Answer` and `Create` carry secrets, production code never prints a `Request`; `Show` exists for tests.

### Wire format

`u32 little-endian body length | u8 kind | body`. Body is at most 4096 bytes. A string is `u16 little-endian length`
followed by UTF-8. Booleans and `Power` are one byte.

| Kind | Message | Kind | Message |
|---|---|---|---|
| 1 | Hello | 65 | Users: `u16` count, then strings |
| 2 | Begin | 66 | Prompt: secret, text |
| 3 | Answer | 67 | Info |
| 4 | Cancel | 68 | Failed |
| 5 | AdminBegin | 69 | Accepted |
| 6 | Create: user, password | 70 | AdminAccepted |
| 7 | PowerAct | 71 | Created |
| 8 | Console | 100 | Start, daemon to worker only: display, cookie path |

### `native/bouncer.h`

```c
/* Every int function returns 0 or a non-negative value on success and -errno on failure. */
int  bouncer_pam_auth(int fd, const char *service, const char *user, const char *tty, void **handle);
int  bouncer_pam_putenv(void *handle, const char *assignment);
int  bouncer_pam_open(void *handle);
int  bouncer_pam_run(void *handle, const char *user, const char *path, const char *arg);
void bouncer_pam_close(void *handle);

int  bouncer_socketpair(int out[2]);
/* argv and envp are blocks of NUL-terminated strings back to back; the length counts every NUL. fd -1 = none. */
int  bouncer_spawn(const char *user, const char *argv, size_t argv_len, const char *envp, size_t envp_len,
                   int fd3, int fd4, const char *log_path);
int  bouncer_wait_any(int *status);          /* WNOHANG; 0 when no child has exited */
int  bouncer_kill(int pid, int signal);
int  bouncer_poll2(int a, int b, int timeout_ms); /* bit 0: a readable, bit 1: b readable */
int  bouncer_read(int fd, void *buf, size_t n);
int  bouncer_write_all(int fd, const void *buf, size_t n);
int  bouncer_term_requested(void);
int  bouncer_vt_activate(int vt);
int  bouncer_random(void *buf, size_t n);
int  bouncer_write_private(const char *path, const char *owner, const void *buf, size_t n); /* 0600, O_NOFOLLOW */
int  bouncer_in_group(const char *user, const char *group);
int  bouncer_harden(void);                   /* RLIMIT_CORE 0, PR_SET_DUMPABLE 0, mlockall */
void bouncer_wipe(void *buf, size_t n);
int  bouncer_run_stdin(const char *argv, size_t argv_len, const void *input, size_t n); /* waits, returns exit code */

int  bouncer_draw_open_x(const char *font, const char *brand_font);
int  bouncer_draw_open_close_button(void);     /* small raised window, top right of the primary monitor */
int  bouncer_draw_ping(void);                  /* XSync round trip */
int  bouncer_rescue_connect(void);             /* connects to /run/bouncer-rescue.sock */
int  bouncer_draw_open_image(int w, int h, const char *font, const char *brand_font);
void bouncer_draw_size(int *x, int *y, int *w, int *h);   /* primary monitor */
void bouncer_draw_rect(double x, double y, double w, double h, double radius, uint32_t rgb, double stroke);
void bouncer_draw_circle(double cx, double cy, double r, uint32_t rgb, double stroke);
void bouncer_draw_icon(int icon, double x, double y, double size, uint32_t rgb);
double bouncer_draw_text(int face, double x, double y, double size, uint32_t rgb, const char *utf8);
double bouncer_draw_measure(int face, double size, const char *utf8);
int  bouncer_draw_present(void);
int  bouncer_draw_save_png(const char *path);
int  bouncer_draw_event(int timeout_ms, int socket_fd, struct bouncer_event *out);
```

`stroke` 0 means fill. Icons: 0 person, 1 back, 2 eye, 3 eye with slash, 4 power, 5 drop mark. Faces: 0 text, 1 brand.
`struct bouncer_event` is `{int kind; int x; int y; uint32_t keysym; uint32_t modifiers; char text[32];}`, with kind
0 timeout, 1 key, 2 click, 3 redraw, 4 socket readable, 5 display lost.

`bouncer_pam_auth` runs authenticate and `pam_acct_mgmt`, and handles `PAM_NEW_AUTHTOK_REQD` with `pam_chauthtok`.
Its conversation callback sends kinds 66 to 68 and waits for kind 3 or 4. `bouncer_pam_run` forks, calls
`initgroups`, `setgid` and `setuid`, verifies that root cannot be regained, changes to the home directory and runs
the program with the PAM environment. It returns the exit status.

### Session

- PAM items: `PAM_TTY=:N`, `PAM_XDISPLAY=:N`.
- Set before opening: `XDG_SEAT=seat0`, `XDG_VTNR=1`, `XDG_SESSION_TYPE=x11`, `XDG_SESSION_CLASS=user`,
  `XDG_SESSION_DESKTOP=i3`, `XDG_CURRENT_DESKTOP=i3`, `DESKTOP_SESSION=i3`.
- Set after opening: `DISPLAY`, `XAUTHORITY=/run/user/UID/bouncer-xauth`, `HOME`, `USER`, `LOGNAME`, `SHELL`, `PATH`.
- Xorg: `/usr/bin/Xorg -displayfd 3 -auth /run/bouncer/server.auth -nolisten tcp -noreset -background none -keeptty vt1`.
- `system/xsession`: source `/etc/profile`, source `$HOME/.profile` if present, `exec /etc/X11/Xsession i3`.

## 6. Cards

Model for every worker: `opendesign/deepseek-v4.1-flash-eco`. Launch: `scripts/card CARD`, which runs
`opencode run -m opendesign/deepseek-v4.1-flash-eco` with the prompt in `.worktrees/bouncer-CARD`. Every Blood card
starts with failing tests. `scripts/check` is adapted from bmux and prints `PASS FILE N tests`.

### Card `bootstrap` (orchestrator, not a worker)

- `git init -b main`; copy this plan and the prompt; commit `docs(plan): add bouncer`.
- Add the contract files, `AGENTS.md`, `.gitignore`, package manifests, and compiling stubs.
- Adapt `cc`, `check`, `build` and `card` from bmux. Remove `vendor` calls: only `std` is used.
- Convert the two fonts with fontTools, which is installed. Copy the OFL file.
- Prove the riskiest assumption first: a tiny Blood binary that links PAM, cairo, freetype and X11.
- Done: `scripts/build --check` exits 0. Commit `chore: scaffold bouncer workspace and contracts`.

### Shards

Each card owns `X.blood` and `X_tests.blood`, plus the extra files shown. No two cards share a file.

| Card | Owned files | After | Done-check | Commit |
|---|---|---|---|---|
| `wire` | `core/wire` | bootstrap | `scripts/check core/wire.blood 10` | `feat(core): add greeter wire format` |
| `accounts` | `core/accounts` | bootstrap | `scripts/check core/accounts.blood 10` | `feat(core): add account rules` |
| `flow` | `core/flow` | bootstrap | `scripts/check core/flow.blood 14` | `feat(core): add greeter flow` |
| `layout` | `core/layout` | bootstrap | `scripts/check core/layout.blood 8` | `feat(core): add greeter layout` |
| `session` | `core/session` | bootstrap | `scripts/check core/session.blood 6` | `feat(core): add session launch data` |
| `seat` | `core/seat` | bootstrap | `scripts/check core/seat.blood 12` | `feat(core): add seat state machine` |
| `native-pam` | `native/pam`, `native/pam.c` | bootstrap | `scripts/check native/pam.blood 5` | `feat(native): add PAM boundary` |
| `native-sys` | `native/sys`, `native/sys.c` | bootstrap | `scripts/check native/sys.blood 9` | `feat(native): add process and VT boundary` |
| `native-draw` | `native/draw`, `native/draw.c` | bootstrap | `scripts/check native/draw.blood 6` | `feat(native): add cairo drawing boundary` |
| `rescue` | Remaining `system/*` except `login-rescue`, extend `scripts/install`, `scripts/test-rescue` | bootstrap, login-rescue-install | `scripts/test-rescue` prints `PASS rescue 37 tests` | `feat(rescue): add revert, trial and console fallback` |
| `greet` | `app/greet` | wire, flow, layout, native-draw, native-sys | `scripts/check app/greet.blood 6` | `feat(app): add greeter` |
| `bar` | `app/bar` | native-draw, native-sys | `scripts/check app/bar.blood 5` | `feat(app): add always-available exit button` |
| `worker` | `app/worker` | wire, session, native-pam, native-sys | `scripts/check app/worker.blood 5` | `feat(app): add login worker` |
| `daemon` | `app/daemon`, `app/main` (`app/main.blood` only) | wire, accounts, session, seat, native-sys, greet, bar, worker | `scripts/check app/daemon.blood 8 && scripts/build` | `feat(app): add seat daemon and entry point` |
| `vm` | `scripts/vm`, `scripts/vm-guest`, `docs/smoke-tests.md` | daemon, rescue | `scripts/vm run` prints `PASS vm 26 checks` | `test(vm): add end-to-end login test` |
| `docs` | `README.md`, `docs/rescue.md`, `assets/screenshot.png` | vm | `test -s README.md -a -s docs/rescue.md -a -s assets/screenshot.png` | `docs: add README and rescue guide` |

### Card details

**`wire`** — `encode_request(r: Request) -> Vec<u8>`, `decode_request(kind: u8, body: [u8]) -> Request fails { std.Malformed }`,
and the matching `encode_reply` and `decode_reply`; `frame_len(header: [u8]) -> i64 fails { std.Malformed }`. Test every
message as a round trip, a 4096-byte body, a 4097-byte refusal, a short string, trailing bytes, an unknown kind and
invalid UTF-8.

**`accounts`** — `parse_users(passwd: str) -> Vec<str>` keeps UID 1000 to 60000 and drops shells ending in `nologin` or
`false`; `username_error(name: str) -> Option<str>`; `password_error(user: str, password: str) -> Option<str>`. Test
boundaries, malformed lines, a leading `-`, `:` in a name, uppercase, `~` and backtick in a password, and 7, 8, 256 and 257 byte passwords.

**`flow`** — pure greeter state. `Flow.start(names: Vec<str>)`, `Flow.reply(mut self, r: Reply)`,
`Flow.key(mut self, keysym: u32, modifiers: u32, text: str) -> Option<Request>`,
`Flow.activate(mut self, c: Control) -> Option<Request>`, and `Flow.view(self) -> View`. `View` holds title, placeholder,
shown text, message, error flag, pending power confirmation, focus, reveal flag and menu flag. One user is preselected; otherwise ask for a name.
The secret clears after submit, cancel, failure and back. Hidden text shows one `*` per character. Mismatched
confirmation returns to the password step with `Passwords do not match`. `ShellItem` and Ctrl+Alt+2 both return `Console` from every
state, including while a reply is pending. `~` and the backtick never enter any field.

**`layout`** — `layout(x: i32, y: i32, w: i32, h: i32) -> Layout` with one `Rect` per item in the Screen section and its
scale, plus `hit(l: Layout, menu: bool, x: i32, y: i32) -> Control`. Test 1920x1080, 2160x3840 and 1024x768: nothing
overlaps, everything stays on screen, and every button target is at least 34 logical pixels.

**`session`** — `xauth_record(display: str, cookie: [u8]) -> Vec<u8>` for FamilyWild (`0xffff`) and
`MIT-MAGIC-COOKIE-1`; `pam_env(display: str) -> Vec<str>`; `xorg_argv() -> Vec<str>`. Test exact bytes and exact lists.

**`seat`** — `Console` is accepted in every phase that has a greeter. Pure daemon phases: `Starting`, `Greeting`, `Authenticating`, `AdminChecking`, `AdminReady`, `Creating`,
`Launching`, `InSession`, `Stopping`. `Seat.step(mut self, e: Event, now_ms: i64) -> Vec<Action>`. Define `Event` and
`Action` in this file. Test out-of-phase requests, the 20-second and 120-second limits, a single use of administrator
approval, three crashes in 60 seconds, crashes further apart, and return to the greeter after logout.

**`native-pam`** — implement the PAM functions. Unprivileged tests cover a missing service, cancelled and closed
sockets, oversized answers and `NULL` handling. Never attempt a real account in unit tests; the VM does that.

**`native-sys`** — implement the system functions. Test the socket pair, partial writes, polling, exit codes, closed
descriptors in a child, `0600` mode, refusal to follow a symlink, group lookup and stdin delivery. Use only `TempDir`.

**`native-draw`** — implement drawing through one backing surface. Load fonts with `FT_New_Face` and
`cairo_ft_font_face_create_for_ft_face`. X mode uses RandR for the primary monitor, fills the others with ground, sets
input focus and reads text with `Xutf8LookupString`. The drop is the path in
`bloodstack/assets/bloodstack-favicon.svg`. Tests use the image backend and check pixels.

**Prerequisites** — [login-rescue.md](login-rescue.md) owns the `login-rescue` and `login-rescue-install` cards.
The first supplies `system/login-rescue` and `scripts/test-login-rescue`. The second supplies `scripts/install`.
`scripts/install --rescue-only` installs only `/usr/local/sbin/login-rescue` (root:root, 0755). Add `--dry-run` to
preview the single file or `--destdir DIR` to stage in a trusted absolute directory as the caller. Neither requires
root. Full installation remains unavailable until the `rescue` card.

**`rescue`** — implement the rest of section 4, all three units, the key watcher, the GRUB script, `/etc/pam.d/bouncer` and `/etc/pam.d/bouncer-admin`. `bouncer` copies the
host's `gdm-password` rules; `bouncer-admin` has only `common-auth` and `common-account`. Extend `scripts/install` while
preserving `--rescue-only`, `--dry-run` and `--destdir DIR`. Only a live full install creates the system user. It never
starts bouncer, changes the boot default or reverts anything.
It does enable the key watcher and run `update-grub`, after validating the new entry with
`grub-script-check`.
`scripts/test-rescue` runs `bouncer-ctl` against a temporary root with stub `systemctl` and `systemd-run` commands. It
covers: trial refused without SSH; timer armed before start; no start if arming fails; boot default unchanged by a trial;
keep refused when inactive; enable refused without a pass or after a binary change; trial refused for missing or non-root-owned
`login-rescue`; revert, timer and failure unit delegate to the same command; revert propagates failures; status without root;
trial refused without the key watcher, the GRUB entry, port 22229 or `mosh-server`; `shell` after a hung stop. Feed the watcher recorded event
bytes to test a 3-second hold, a short press, a missing key, both left and right modifiers, an unplugged keyboard, and
no action while GDM is active. For `~`,
test one press in the login phase, a missing phase file, no action in the session phase or on tty2, a switch that
succeeds, and a switch that times out and falls through to `bouncer-ctl shell`. For the socket and watchdog, test: exit
byte, unknown byte, a wrong user, bar silent, greeter silent, both healthy, no first byte, no action in the session
phase, and the generated tty2 drop-in with both recovery commands.

**`greet`** — `run(args: Vec<str>) -> u8`. Connect flow, layout and drawing to fd 3. Never block: ping and send `g` every second, even
while waiting for PAM. Leave the red X area to the bar. `--render STATE --size WxH --out FILE`
draws one of `password`, `reveal`, `error`, `create`, `menu` offscreen. `--demo` opens a normal window with fake replies
and no authentication.

**`bar`** — `run(args: Vec<str>) -> u8`. Open the close-button window, ping, send `b` every second, send `x` on click, and
raise the window when it is obscured. Reconnect to the socket if it drops. Import no flow, wire or PAM code.

**`worker`** — `run(args: Vec<str>) -> u8` for `login USER` and `admin USER`. Admin mode checks PAM, then group `sudo`,
sends `AdminAccepted` and exits. Login mode sends `Accepted`, waits for `Start`, opens the session, writes the user
cookie, runs `xsession`, then closes the session.

**`daemon`** — perform the `Seat` actions, including account creation and
`/usr/bin/systemctl suspend|reboot|poweroff`. `main` dispatches `daemon`, `greet`, `bar`, `worker` and `--help`; anything else
exits 2. `daemon` refuses to run unless it is root. Logs name phases and exit codes, never usernames typed by a guest or
any answer.

**`vm`** — read and follow the [rescue worker prompt](../prompts/login-rescue.md) and
[acceptance criteria for checks 22–26](login-rescue.md#vm-checks). Use one suite for all 26 checks.
Boot an Ubuntu 24.04 cloud image with a throwaway overlay, a NoCloud seed made by `xorriso`, and SSH forwarded
to localhost. Drive keys through QEMU's monitor and judge results over SSH.

1. The greeter appears and tty2 has a getty.
2. A wrong password is refused.
3. A correct password starts i3 with an active `seat0` session.
4. Logout returns to the greeter.
5. A created account can sign in, and is not in `sudo`.
6. A non-administrator cannot approve creation.
7. Ctrl+Alt+F2 reaches the text login.
8. Killing the daemon brings GDM back.
9. An unconfirmed trial brings GDM back.
10. After `enable`, a reboot shows bouncer; `revert` and another reboot show GDM.
11. With sign-in deliberately broken, the `SHELL` menu item reaches a working text login.
12. With Xorg and the daemon frozen by SIGSTOP, holding the rescue key reaches a working text login.
13. The GRUB rescue entry boots to a text login with no display manager, and `revert` works there.
14. One `~` press on a healthy login screen reaches the text login, and Ctrl+Alt+F1 returns to the greeter.
15. One `~` press reaches the text login within 5 seconds in each frozen case: greeter, Xorg, daemon, and all three.
    GDM does not start over it.
16. `~` types normally in i3 and in the text shell.
17. After a cold boot with nobody signed in, SSH and mosh both give a shell, and `sudo bouncer-ctl revert` works there.
18. One click on the red X closes the login screen and reaches Kevin's password prompt, then fish. It also works with the
    daemon frozen, and within the 3-second window with the greeter frozen.
19. With no input at all, freezing Xorg, the greeter or the bar opens the shell prompt within 6 seconds.
20. A slow PAM reply of 30 seconds does not trigger the watchdog.
21. One open SSH session survives sign-in, logout, a frozen Xorg, `bouncer-ctl shell` and `revert`.
22. `login-rescue i3` starts on the caller's console and returns to the same shell on exit.
23. SSH starts usable i3 on tty7 or proves the complete console fallback.
24. A second i3 request preserves the existing desktop without starting another.
25. `login-rescue ubuntu` restores GDM across a reboot from both the console and SSH, in separate runs.
26. A failed GDM start returns exit code 3 and leaves the armed recovery timer running.

The worker writes the harness. **Ask the user before downloading the image and guest packages or running the VM.**
The orchestrator runs `scripts/vm prepare` and `scripts/vm run` in the worker's checkout and returns the results.
Independent checks can run in parallel on separate overlays. Missing evidence blocks completion.

**`docs`** — extend the existing README with a real VM screenshot once the greeter works. Keep the verified CLI
quickstart. `docs/rescue.md` must fit on one phone screen.

## 7. Worker prompt

**Target:** a one-card implementation worker on `opendesign/deepseek-v4.1-flash-eco`.
Expert gap: privilege separation and a recovery path come before looks. Raw material: the C headers, PAM files and Blood
source on this machine. Methods: test-first pure state machines, narrow C boundary. Outside judge: `scripts/check`, then
the VM.

**Success Criteria:** the card's done-check. **External Context:** the card's files and the paths named in the prompt.

**Optimized Prompt** (saved as `prompts/bouncer-card.md`):

```prompt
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
```

**Adapter Notes:** `{{CARD}}` is the only variable; `scripts/card` fills it from its argument, so every card has a value.
**Eval Set (prepared, not run):** `wire` for a pure card, `native-sys` for a C card, `rescue` for a shell card. A pass is
a green done-check with no forbidden file changed.
**Optimization Log:** added the no-sudo and secret rules, and replaced the dead `blood-code` path. Rejected per-card
prompts and authd integration.
**Residual Risks:** an eco worker may struggle with the PAM card. After two failed attempts the orchestrator takes it.

## 8. Order and approval gates

1. [x] Approve this plan. Orchestrator runs `bootstrap`. Done 2026-12-27: `./bouncer` links PAM, cairo,
   freetype, X11 and Xrandr and exits 0. `argv` and `envp` became byte blocks, because `Vec<str>` cannot cross the C ABI.
2. [ ] **Ask user:** launch workers. Run the core, native and rescue cards at most three at a time, then `greet` and
   `worker` together, then `daemon`. The orchestrator reruns each done-check and reads each diff before merging.
3. [ ] Review the look with `./bouncer greet --demo` and the offscreen renders. Kevin approves it.
4. [ ] The orchestrator reviews all C and every privileged path by hand.
5. [ ] **Ask user** before VM setup and execution. Record all 26 passing checks, including the SSH outcome.
6. [ ] Confirm both [login-rescue gates](login-rescue.md#order), including Kevin's separate host console test.
   Then **ask user, sudo:** `scripts/install --dry-run`, then `sudo scripts/install`. GDM is still in charge.
7. [ ] **Kevin, phone on mobile data, Wi-Fi off:** reboot and leave the PC at the GDM login screen. Run the mosh
   command, then `sudo bouncer-ctl status`. Repeat once from the GRUB rescue entry. Do not continue if either fails.
   Keep a phone session open during the trial.
8. [ ] **Kevin, sudo, after saving all work:** `sudo bouncer-ctl trial 5`. This closes the current desktop.
9. [ ] Before signing in, click the red X and sign in to fish. Start a new trial and do the same with `~`. Freeze bouncer's Xorg from SSH with
   `sudo kill -STOP PID`, touch nothing, and confirm that the shell opens by itself. Restart the trial, then check the `SHELL` menu item, Ctrl+Alt+F2 and the text login. Then sign in, all three monitors, sound, and logout. Run `sudo bouncer-ctl keep`.
10. [ ] Run a second trial. Hold the rescue key, confirm the text login, then let the timer expire, to prove that the revert works on this NVIDIA machine.
11. [ ] **Ask user, sudo:** `sudo bouncer-ctl enable`, then reboot. gdm3 stays installed permanently as the fallback.

### Public repository

- [x] Publish the public repository at `blood-stack/bouncer` and track `origin/main`.
- [x] Document the standalone command with real terminal output and prepare a social preview.
  The installer preview showed only `/usr/local/sbin/login-rescue` and the stub suite passed 16 tests.
  Keep the display manager marked experimental. The later `docs` card still needs VM evidence.
- [ ] Upload the social preview in GitHub settings. Leave the homepage and release empty until a demo or version exists.

## 9. Verification

- Each card: its done-check. Whole tree: `blood check core native app`, `blood lint` and `scripts/build`.
- Look: render `password`, `reveal`, `error`, `create` and `menu` at 1920x1080 and 2160x3840 and inspect every PNG.
- Interaction: `greet --demo` in Xephyr, driven by `xdotool`.
- Login, accounts and rescue: `scripts/vm run`. Host display: steps 7 to 10 above.

## 10. Risks and unverified points

- The `bouncer.h` bindings compile and link. The Blood signatures inside the cards have not been compiled.
- Starting a new Xorg after the greeter causes a brief black screen. Isolation is worth it in version 1.
- Killing a frozen NVIDIA Xorg may leave the console black. The VM cannot prove this; step 9 tests it with SSH open. If
  it fails, do not run `enable`.
- The router's forwarding of TCP 22229 and UDP 60000 to 60030 was not tested from outside; step 7 proves it.
- NVIDIA mode changes and the portrait layout can only be proved in the host trial.
- Killing the daemon ends the desktop session, as with other display managers.
- No fingerprint, smartcard, automatic login, Wayland, multi-seat, input methods or on-screen keyboard. People who
  depend on GDM's accessibility tools should stay on GDM.
