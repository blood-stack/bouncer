# Rescue installer check stopped before execution

The command runner rejected a recursive cleanup trap in a combined integration and staging check. Git status stayed clean, so neither the copy nor the test ran. This was a verification workflow failure. It did not affect login.

Searching for `rm -f style commands are not permitted temporary directory` returned a loopback sandbox incident, which does not address cleanup. Keep integration separate from staging. Reuse the test suite's private temporary directory for the persistent installer checks.

Verified in an isolated temporary directory. A preview created nothing. Two staged installs produced exactly one file matching the source at mode 0755. Invalid directories exited 2 and a symlink destination exited 3. No privileged install or real login ran.
