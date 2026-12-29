#!/usr/bin/env bash
set -e

BRANCH="$(git rev-parse --abbrev-ref HEAD)"

if [ "$BRANCH" = "main" ]; then
    echo "[Blocked] Never commit directly to main!"
    echo "Create a feature branch first:"
    echo "  git checkout -b feat/your-task"
    exit 1
fi

git status -s
if [ -z "$(git status --porcelain)" ]; then
    echo "Nothing to commit. Working tree is clean."
    exit 0
fi

MSG="$1"
JIRA=""
if [ -z "$MSG" ]; then
    echo ""
    echo "Allowed types: feat, fix, docs, test, refactor, build, ci, chore"
    read -r -p "Commit type (e.g. feat): " TYPE
    read -r -p "Scope (optional, e.g. auth, bank, atm, storage, ui): " SCOPE
    read -r -p "Short description: " DESC
    read -r -p "Jira ID (optional, e.g. ATM-21): " JIRA

    if [ -z "$TYPE" ] || [ -z "$DESC" ]; then
        echo "[Error] Commit type and description are required."
        exit 1
    fi

    if [ -z "$SCOPE" ]; then
        MSG="$TYPE: $DESC"
    else
        MSG="$TYPE($SCOPE): $DESC"
    fi
fi

git add -A
if [ -z "$JIRA" ]; then
    git commit -m "$MSG"
else
    git commit -m "$MSG" -m "Refs: $JIRA"
fi

echo ""
echo "Committed on '$BRANCH'. To push your branch:"
echo "  git push -u origin $BRANCH"
