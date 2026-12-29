@echo off
setlocal

for /f "delims=" %%b in ('git rev-parse --abbrev-ref HEAD') do set "BRANCH=%%b"

for /f "delims=" %%s in ('git status --porcelain') do (
    echo [Error] You have uncommitted changes on "%BRANCH%".
    echo Commit or stash them first before syncing with main.
    exit /b 1
)

echo Fetching latest changes from origin...
git fetch origin
if errorlevel 1 exit /b %errorlevel%

if "%BRANCH%"=="main" (
    echo Updating main (fast-forward only)...
    git pull --ff-only origin main
    exit /b %errorlevel%
)

echo Merging origin/main into "%BRANCH%"...
git merge origin/main
if errorlevel 1 (
    echo.
    echo [Conflict] Resolve the conflicted files above, then run:
    echo   git add .
    echo   git commit
    exit /b 1
)

echo Done! "%BRANCH%" is up to date with origin/main.
