# Contributing to ATM Banking System

Welcome! This guide explains how our 5-person team collaborates on the **ATM Banking System** (C++14).

## Quick Start

1. **Sync with `main`** before starting any work:
   ```bash
   git checkout main
   git pull origin main
   ```
2. **Create a short-lived branch** from `main`:
   ```bash
   git checkout -b feat/short-description
   ```
3. **Make small, focused commits** using [Conventional Commits](docs/engineering/git-workflow.md#commit-conventions).
4. **Build and test locally** before pushing:
   ```bash
   # Linux / macOS / Git Bash:
   make clean && make
   # Windows PowerShell / CMD (MinGW):
   mingw32-make clean; mingw32-make
   ```
5. **Push and open a Pull Request** targeting `main`.

## Branching Rules

- `main`: Protected, stable branch. **Never commit or push directly to `main`.**
- `organization`: Project management workspace. Do not use as a development integration branch.
- Working branches: `feat/<desc>`, `fix/<desc>`, `docs/<desc>`, `test/<desc>`, `refactor/<desc>`.

## Pull Request Rules

- Reference the related **Jira issue ID** in your PR description.
- Keep PRs small and focused on one logical change.
- Ensure CI passes and at least **one teammate** reviews and approves your PR.
- Use **Squash and merge** when merging into `main`, then delete the feature branch.

## Detailed Guides

- [Git Workflow & Commands](docs/engineering/git-workflow.md)
- [C++14 Development Standards](docs/engineering/development-standards.md)
- [Testing Strategy](docs/engineering/testing-strategy.md)
