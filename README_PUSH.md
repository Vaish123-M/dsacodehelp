# Daily auto-push setup

This file explains how to set up automatic daily pushes of your local repo to GitHub.

Prerequisites
- Git installed and available in PATH.
- A working remote (origin) configured for the repo. Prefer SSH for non-interactive pushes.

Files added
- `scripts/daily_push.ps1` — PowerShell script that stages, commits with a timestamp, and pushes.

Quick manual test
1. Open PowerShell and run:

```powershell
# run from anywhere; the script defaults to your workspace path
powershell -NoProfile -ExecutionPolicy Bypass -File "C:\Users\vaish\OneDrive\Desktop\dsa-codehelp\scripts\daily_push.ps1"
```

2. Inspect `daily_push.log` in the repo root for results.

Authentication options
- SSH keys (recommended):
  - Generate key: `ssh-keygen -t ed25519 -C "your_email@example.com"` (or use RSA if needed)
  - Add the public key (`~/.ssh/id_ed25519.pub`) to GitHub > Settings > SSH and GPG keys.
  - Ensure the private key is loaded (Pageant or ssh-agent) when the scheduled task runs, or configure the task to run under your user account where the agent can load.

- HTTPS + PAT (less recommended for local scheduled tasks):
  - Create a GitHub Personal Access Token with repo scope.
  - Use Git Credential Manager (recommended) or store credentials in Windows Credential Manager.

Scheduling the script (two options)

Option A — Using schtasks (simple):

Open an elevated PowerShell (or regular if your account has permissions) and run (edit time as needed):

```powershell
# Runs daily at 02:00 (2 AM). Adjust /ST as needed (HH:mm format)
schtasks /Create /SC DAILY /TN "DSA-Daily-Push" /TR "powershell -NoProfile -ExecutionPolicy Bypass -File \"C:\Users\vaish\OneDrive\Desktop\dsa-codehelp\scripts\daily_push.ps1\"" /ST 02:00 /F
```

Notes:
- The scheduled task will run under your user account by default. Make sure your account can access the SSH agent or has the necessary credentials.
- If the task is created to run as another user, you'll need to supply a username/password to schtasks and ensure they have SSH access.

Option B — Using Register-ScheduledTask (PowerShell, more flexible):

```powershell
$action = New-ScheduledTaskAction -Execute 'PowerShell.exe' -Argument '-NoProfile -ExecutionPolicy Bypass -File "C:\Users\vaish\OneDrive\Desktop\dsa-codehelp\scripts\daily_push.ps1"'
$trigger = New-ScheduledTaskTrigger -Daily -At 2am
Register-ScheduledTask -Action $action -Trigger $trigger -TaskName 'DSA-Daily-Push' -Description 'Auto push dsa repo daily' -User "$env:USERNAME" -RunLevel Highest
```

Troubleshooting
- If the scheduled run fails due to authentication, test the script interactively and verify `git push` works without manual password entry.
- Check `daily_push.log` in the repo root for logs and errors.

Security notes
- Avoid embedding tokens or passwords in the script. Prefer SSH keys or the OS credential manager.

Next steps
- Run the script once manually to verify behavior.
- Create scheduled task after confirming it works interactively.
