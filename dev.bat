@echo off
setlocal

set "CMD=%~1"
if "%CMD%"=="" set "CMD=run"

if "%CMD%"=="run" goto :do_run
if "%CMD%"=="sync" goto :do_sync
if "%CMD%"=="commit" goto :do_commit

echo Usage: dev [run^|sync^|commit]
exit /b 1

:do_run
if exist "C:\msys64\ucrt64\bin\g++.exe" set "PATH=C:\msys64\ucrt64\bin;%PATH%"
g++ -std=c++14 -Wall -Wextra -Wpedantic -Isrc -static-libgcc -static-libstdc++ src\main.cpp src\models\*.cpp src\services\*.cpp src\storage\*.cpp src\ui\*.cpp -o atm.exe
if errorlevel 1 exit /b %errorlevel%
atm.exe
exit /b %errorlevel%

:do_sync
for /f "delims=" %%b in ('git rev-parse --abbrev-ref HEAD') do set "BRANCH=%%b"
for /f "delims=" %%s in ('git status --porcelain') do (
    echo [Error] Uncommitted changes on "%BRANCH%". Commit or stash first.
    exit /b 1
)
git fetch origin || exit /b 1
if "%BRANCH%"=="main" (
    git pull --ff-only origin main
    exit /b %errorlevel%
)
git merge origin/main
if errorlevel 1 (
    echo [Conflict] Fix conflicts, then run: git add . ^&^& git commit
    exit /b 1
)
echo Done! "%BRANCH%" is up to date with origin/main.
exit /b 0

:do_commit
for /f "delims=" %%b in ('git rev-parse --abbrev-ref HEAD') do set "BRANCH=%%b"
if "%BRANCH%"=="main" (
    echo [Blocked] Never commit directly to main. Create a branch first:
    echo   git checkout -b feat/your-task
    exit /b 1
)
git status -s
set "HAS_CHANGES="
for /f "delims=" %%s in ('git status --porcelain') do set "HAS_CHANGES=1"
if not defined HAS_CHANGES (
    echo Nothing to commit.
    exit /b 0
)
set "MSG=%~2"
set "JIRA="
if "%MSG%"=="" (
    echo Allowed types: feat, fix, docs, test, refactor, build, ci, chore
    set /p "TYPE=Type (e.g. feat): "
    set /p "SCOPE=Scope (optional, e.g. auth, bank, atm, ui): "
    set /p "DESC=Description: "
    set /p "JIRA=Jira ID (optional, e.g. ATM-21): "
    if "%TYPE%"=="" (echo [Error] Type is required. & exit /b 1)
    if "%DESC%"=="" (echo [Error] Description is required. & exit /b 1)
    if "%SCOPE%"=="" (set "MSG=%TYPE%: %DESC%") else (set "MSG=%TYPE%(%SCOPE%): %DESC%")
)
git add -A
if "%JIRA%"=="" (git commit -m "%MSG%") else (git commit -m "%MSG%" -m "Refs: %JIRA%")
if errorlevel 1 exit /b %errorlevel%
echo Committed on "%BRANCH%". Push with: git push -u origin %BRANCH%
