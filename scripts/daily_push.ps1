Param(
    [string]$RepoPath = "C:\Users\vaish\OneDrive\Desktop\dsa-codehelp",
    [string]$Branch = ""
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

if (-not (Test-Path $RepoPath)) {
    Write-Error "Repo path '$RepoPath' not found. Update the script or pass -RepoPath to point to your repo."
    exit 1
}

Push-Location $RepoPath
try {
    if (-not $Branch) {
        $currentBranch = git rev-parse --abbrev-ref HEAD
    } else {
        $currentBranch = $Branch
    }

    git fetch --all --prune

    $status = git status --porcelain
    $logPath = Join-Path $RepoPath "daily_push.log"

    if (-not [string]::IsNullOrWhiteSpace($status)) {
        git add -A
        $timestamp = (Get-Date).ToString("yyyy-MM-dd HH:mm:ss")
        # Use commit --allow-empty-message in case a hook prevents empty message
        git commit -m "Auto backup: $timestamp"
        git push origin $currentBranch
        $result = "[SUCCESS] Pushed changes to '$currentBranch' at $timestamp"
    } else {
        $result = "[NO_CHANGES] Checked at $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss') - nothing to commit"
    }

    Add-Content -Path $logPath -Value $result
    Write-Output $result
} catch {
    $err = $_.Exception.Message
    $errLine = "[ERROR] $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss') - $err"
    Add-Content -Path (Join-Path $RepoPath "daily_push.log") -Value $errLine
    Write-Error $err
    exit 1
} finally {
    Pop-Location
}
