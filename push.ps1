
# ==========================================
# CP REPOSITORY AUTOMATION
# ==========================================

$ErrorActionPreference = "Stop"

# Configuration
$Repo = "D:\Code\CP"
$Branch = "main"
$Readme = Join-Path $Repo "README.md"

Set-Location $Repo

Write-Host "`n==========================================" -ForegroundColor Cyan
Write-Host "       CP REPOSITORY AUTOMATION"
Write-Host "==========================================`n" -ForegroundColor Cyan

# ==========================================
# 1. DELETE ALL EXECUTABLES
# ==========================================

Write-Host "[1/5] Cleaning executable files..." -ForegroundColor Yellow

$Executables = Get-ChildItem -Path $Repo -Filter "*.exe" -File -Recurse -Force

$Deleted = $Executables.Count

foreach ($File in $Executables) {
    Write-Host "Deleting: $($File.FullName)"
    Remove-Item -LiteralPath $File.FullName -Force
}

Write-Host "Deleted $Deleted executable files." -ForegroundColor Green

# ==========================================
# 2. COUNT CPP FILES
# ==========================================

Write-Host "`n[2/5] Counting solved problems..." -ForegroundColor Yellow

$CppFiles = Get-ChildItem -Path $Repo -Filter "*.cpp" -File -Recurse -Force
$Solved = $CppFiles.Count

Write-Host "Total problems solved: $Solved" -ForegroundColor Green

# ==========================================
# 3. UPDATE README
# ==========================================

Write-Host "`n[3/5] Updating README.md..." -ForegroundColor Yellow

if (-not (Test-Path -LiteralPath $Readme)) {
    throw "README.md not found at $Readme"
}

$StartMarker = "<!-- CP_STATS_START -->"
$EndMarker = "<!-- CP_STATS_END -->"

$StatsBlock = @"
$StartMarker
## Problem Solving Progress

**Total problems solved: $Solved**

$EndMarker
"@

$Content = [System.IO.File]::ReadAllText($Readme)

$Pattern = '(?s)<!-- CP_STATS_START -->.*?<!-- CP_STATS_END -->'

if ($Content -match $Pattern) {
    $Content = [regex]::Replace(
        $Content,
        $Pattern,
        [System.Text.RegularExpressions.MatchEvaluator]{
            param($Match)
            $StatsBlock.TrimEnd()
        },
        1
    )
}
else {
    $Content = $Content.TrimEnd() + "`r`n`r`n" + $StatsBlock
}

[System.IO.File]::WriteAllText(
    $Readme,
    $Content,
    [System.Text.UTF8Encoding]::new($false)
)

Write-Host "README updated successfully." -ForegroundColor Green

# ==========================================
# 4. GIT ADD AND COMMIT
# ==========================================

Write-Host "`n[4/5] Staging and committing changes..." -ForegroundColor Yellow

git add -A

if ($LASTEXITCODE -ne 0) {
    throw "Git add failed."
}

git diff --cached --quiet

if ($LASTEXITCODE -eq 1) {
    $CommitMessage = "Update CP solutions - $Solved problems"

    git commit -m $CommitMessage

    if ($LASTEXITCODE -ne 0) {
        throw "Git commit failed."
    }
}
elseif ($LASTEXITCODE -eq 0) {
    Write-Host "No changes to commit." -ForegroundColor DarkGray
}
else {
    throw "Git diff failed."
}

# ==========================================
# 5. PUSH TO GITHUB
# ==========================================

Write-Host "`n[5/5] Pushing to origin/$Branch..." -ForegroundColor Yellow

git push -u origin $Branch

if ($LASTEXITCODE -ne 0) {
    throw "Git push failed."
}

# ==========================================
# SUCCESS
# ==========================================

Write-Host "`n==========================================" -ForegroundColor Green
Write-Host "              SUCCESS!"
Write-Host "==========================================" -ForegroundColor Green

Write-Host "`nProblems solved  : $Solved"
Write-Host "EXE files deleted: $Deleted"
Write-Host "Branch           : $Branch"
Write-Host "Repository       : $Repo"

Write-Host "`nAll changes pushed successfully!" -ForegroundColor Green

Read-Host "`nPress Enter to exit"
