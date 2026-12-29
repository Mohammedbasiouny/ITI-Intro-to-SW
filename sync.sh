#!/usr/bin/env bash
set -e

BRANCH="$(git rev-parse --abbrev-ref HEAD)"

if [ -n "$(git status --porcelain)" ]; then
    echo "[Error] You have uncommitted changes on '$BRANCH'."
    echo "Commit or stash them first before syncing with main."
    exit 1
fi

echo "Fetching latest changes from origin..."
git fetch origin

if [ "$BRANCH" = "main" ]; then
    echo "Updating main (fast-forward only)..."
    git pull --ff-only origin main
    exit 0
fi

echo "Merging origin/main into '$BRANCH'..."
if ! git merge origin/main; then
    echo ""
    echo "[Conflict] Resolve the conflicted files above, then run:"
    echo "  git add ."
    echo "  git commit"
    exit 1
fi

echo "Done! '$BRANCH' is up to date with origin/main."
