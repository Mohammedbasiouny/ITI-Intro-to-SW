@echo off
setlocal

for /f "delims=" %%b in ('git rev-parse --abbrev-ref HEAD') do set "BRANCH=%%b"

if "%BRANCH%"=="main" (
    echo [Blocked] Never commit directly to main!
    echo Create a feature branch first:
    echo   git checkout -b feat/your-task
    exit /b 1
)

git status -s
set "HAS_CHANGES="
for /f "delims=" %%s in ('git status --porcelain') do set "HAS_CHANGES=1"
if not defined HAS_CHANGES (
    echo Nothing to commit. Working tree is clean.
    exit /b 0
)

set "MSG=%~1"
if "%MSG%"=="" (
    echo.
    echo Allowed types: feat, fix, docs, test, refactor, build, ci, chore
    set /p "TYPE=Commit type (e.g. feat): "
    set /p "SCOPE=Scope (optional, e.g. auth, bank, atm, storage, ui): "
    set /p "DESC=Short description: "
    set /p "JIRA=Jira ID (optional, e.g. ATM-21): "
) else (
    goto :do_commit
)

if "%TYPE%"=="" (
    echo [Error] Commit type is required.
    exit /b 1
)
if "%DESC%"=="" (
    echo [Error] Description is required.
    exit /b 1
)

if "%SCOPE%"=="" (
    set "MSG=%TYPE%: %DESC%"
) else (
    set "MSG=%TYPE%(%SCOPE%): %DESC%"
)

:do_commit
git add -A
if "%JIRA%"=="" (
    git commit -m "%MSG%"
) else (
    git commit -m "%MSG%" -m "Refs: %JIRA%"
)
if errorlevel 1 exit /b %errorlevel%

echo.
echo Committed on "%BRANCH%". To push your branch:
echo   git push -u origin %BRANCH%
