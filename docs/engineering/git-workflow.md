# Git Workflow & Team Process

## 1. Branching Strategy (Trunk-Based Development)

- **`main`**: Protected, stable branch containing reviewed and tested work. Never commit or push directly to `main`.
- **`organization`**: Project coordination and management workspace. Do not use it as the default development integration branch.
- **Working branches** (always created from the latest `main`):
  - `feat/<short-description>` — new functionality (e.g., `feat/customer-authentication`)
  - `fix/<short-description>` — bug fixes (e.g., `fix/invalid-pin-handling`)
  - `docs/<short-description>` — documentation (e.g., `docs/activity-diagrams`)
  - `test/<short-description>` — test-related changes (e.g., `test/withdrawal-validation`)
  - `refactor/<short-description>` — refactoring

### Core Rules
1. Nobody develops or pushes directly to `main`.
2. Every change goes through a Pull Request targeting `main`.
3. Branches must be short-lived and start from the latest `main`.
4. Sync your branch with `main` before merging.
5. Never force-push shared branches or rewrite shared commit history.
6. Never merge unfinished or failing work.

---

## 2. Commit Conventions

We use **Conventional Commits**:

```text
<type>(<scope>): <description>
```

**Allowed types:** `feat`, `fix`, `docs`, `test`, `refactor`, `build`, `ci`, `chore`

**Examples:**
- `feat(auth): implement PIN validation`
- `feat(account): add balance inquiry`
- `fix(transfer): reject invalid destination accounts`
- `docs(uml): add activity diagrams`
- `test(withdrawal): cover insufficient balance`
- `ci(build): add C++14 validation workflow`

**Guidelines:**
- Keep commits small and focused (one logical change per commit).
- Avoid vague messages like `update`, `changes`, or `final`.
- Do not combine unrelated documentation and code changes.
- Reference Jira issue IDs in PR descriptions and, where helpful, commit messages.

---

## 3. Daily Git Commands (Windows & Linux)

1. **Start a new branch from the latest `main`:**
   ```bash
   git checkout main
   git pull origin main
   git checkout -b feat/your-feature
   ```
2. **Check current branch and working tree:**
   ```bash
   git status
   ```
3. **Sync your feature branch with `main`:**
   ```bash
   git fetch origin
   git merge origin/main
   ```
4. **Validate the project locally:**
   ```bash
   make clean && make
   make test
   ```
5. **Create a focused commit:**
   ```bash
   git add <files>
   git commit -m "feat(scope): short description"
   ```
6. **Push your branch:**
   ```bash
   git push -u origin feat/your-feature
   ```
7. **Create a Pull Request** (via GitHub web UI or `gh` CLI):
   ```bash
   gh pr create --base main --fill
   ```
8. **Check PR and CI status:**
   ```bash
   gh pr status
   gh pr checks
   ```
9. **Clean up after your PR is merged:**
   ```bash
   git checkout main
   git pull origin main
   git branch -d feat/your-feature
   ```

---

## 4. Agile SDLC & Jira Process

Jira is our source of truth for task status:
- **Statuses:** `Backlog` → `To Do` → `In Progress` → `In Review` → `Done`
- **Definition of Ready:** Clear scope, acceptance criteria, owner assigned, dependencies identified, Jira issue linked.
- **Definition of Done:** Implementation complete, build succeeds, relevant tests pass, PR reviewed and merged, documentation updated, no known critical defects.
- **Quick Check-in:** *What did I complete? What am I working on? What is blocking me?*
