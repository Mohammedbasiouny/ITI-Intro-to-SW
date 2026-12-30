#!/usr/bin/env bash
set -e

CMD="${1:-run}"

case "$CMD" in
    run)
        EXTRA_FLAGS=""
        case "$(uname -s)" in
            MINGW*|MSYS*)
                [ -d "/c/msys64/ucrt64/bin" ] && export PATH="/c/msys64/ucrt64/bin:$PATH"
                EXTRA_FLAGS="-static-libgcc -static-libstdc++"
                ;;
        esac
        g++ -std=c++14 -Wall -Wextra -Wpedantic -Isrc $EXTRA_FLAGS src/main.cpp src/models/*.cpp src/services/*.cpp src/storage/*.cpp src/ui/*.cpp -o atm
        ./atm
        ;;
    sync)
        BRANCH="$(git rev-parse --abbrev-ref HEAD)"
        if [ -n "$(git status --porcelain)" ]; then
            echo "[Error] Uncommitted changes on '$BRANCH'. Commit or stash first."
            exit 1
        fi
        git fetch origin
        if [ "$BRANCH" = "main" ]; then
            git pull --ff-only origin main
        elif ! git merge origin/main; then
            echo "[Conflict] Fix conflicts, then run: git add . && git commit"
            exit 1
        else
            echo "Done! '$BRANCH' is up to date with origin/main."
        fi
        ;;
    commit)
        BRANCH="$(git rev-parse --abbrev-ref HEAD)"
        if [ "$BRANCH" = "main" ]; then
            echo "[Blocked] Never commit directly to main. Create a branch first:"
            echo "  git checkout -b feat/your-task"
            exit 1
        fi
        git status -s
        if [ -z "$(git status --porcelain)" ]; then
            echo "Nothing to commit."
            exit 0
        fi
        MSG="$2"
        JIRA=""
        if [ -z "$MSG" ]; then
            echo "Allowed types: feat, fix, docs, test, refactor, build, ci, chore"
            read -r -p "Type (e.g. feat): " TYPE
            read -r -p "Scope (optional, e.g. auth, bank, atm, ui): " SCOPE
            read -r -p "Description: " DESC
            read -r -p "Jira ID (optional, e.g. ATM-21): " JIRA
            if [ -z "$TYPE" ] || [ -z "$DESC" ]; then
                echo "[Error] Type and description are required."
                exit 1
            fi
            if [ -z "$SCOPE" ]; then MSG="$TYPE: $DESC"; else MSG="$TYPE($SCOPE): $DESC"; fi
        fi
        git add -A
        if [ -z "$JIRA" ]; then git commit -m "$MSG"; else git commit -m "$MSG" -m "Refs: $JIRA"; fi
        echo "Committed on '$BRANCH'. Push with: git push -u origin $BRANCH"
        ;;
    *)
        echo "Usage: ./dev.sh [run|sync|commit]"
        exit 1
        ;;
esac
