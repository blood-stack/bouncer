# The fullscreen preview did not provide an escape

The signed-in preview advertised a shell. The red X, grave key, Shell menu and countdown instead
redrew the same window. A frozen event loop could never run the countdown. The user could not
test a real exit. The preview had closed and i3 had focus when the issue was reported.

The memory search for "fullscreen i3 preview escape keys no exit" returned unrelated i3 IPC,
application startup and audio cases. No registered fix applied. The original Tk callbacks selected
the simulated console, and only Escape and the Exit button destroyed the window.

The first regression run against the old callbacks under Xvfb and i3 failed with
`AssertionError: red X left preview open`. The new [launcher](../../scripts/preview-login) owns
the window as a child. When a rescue control fires or the child stops sending heartbeats for
three seconds, the launcher removes the child and starts interactive fish in xterm. The preview
never authenticates anyone. Escape and Exit return directly to the prior workspace.

Verified on a private 3840×2160 display. `scripts/test-preview-login` returned 0 with
`PASS preview 7 exits`. It checked the X window disappeared, fish actually ran for each of
five rescue routes, and the original workspace returned in all seven cases. The 16 stub
tests and workspace check passed. This covers the preview only. A real Xorg or kernel hang
still requires an independent recovery path.
