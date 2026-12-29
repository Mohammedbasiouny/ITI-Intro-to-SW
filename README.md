# ATM Banking System

An educational **C++14 console ATM & Banking Simulation System** built by a 5-person team for the ITI Software Engineering course. It simulates a customer ATM terminal (login, balance inquiry, deposit, withdrawal, transfer, PIN change, mini statement, receipts) and a Bank Admin console (account/card creation, card block/unblock, ATM cash refill, account search, transaction log) backed by local CSV files.

> **Current Status (`ATM-30`):** This repository currently contains a **compilable C++14 project skeleton and agreed shared interfaces**, not a completed ATM application. Running the binary verifies that all layers compile and link, while banking operations, menus, and CSV persistence are still `TODO` stubs being implemented by teammates.

---

## Project Structure

- `src/models/` — Core domain data classes (`User`, `Customer`, `Admin`, `Account`, `Card`, `Transaction`, `TransactionType`). They represent bank entities and hold domain data without console menus or file I/O.
- `src/services/` — Classes that coordinate banking operations. `Bank` manages accounts, customers, admins, deposits, transfers, and transaction history, while `ATM` manages the active card session, available ATM cash, cash withdrawals, and receipts.
- `src/storage/` — Local CSV persistence (`FileManager`) that loads and saves `Bank` and `ATM` state under `data/`.
- `src/ui/` — Console interface and controller (`ATMSystem`) that owns `Bank`, `ATM`, and `FileManager`, displays menus, reads/validates user input, and connects user actions to services.
- `src/main.cpp` — Minimal entry point that constructs `ATMSystem("data")` and calls `run()`.
- `data/` — Local simulation CSV files (`accounts.csv`, `transactions.csv`). Never commit real customer data or real passwords.
- `docs/` — Requirements, UML diagrams, architecture overview, design decisions, team ownership, and engineering workflow.
- `tests/` — Manual test cases (`tests/test-cases.md`) and future automated tests.

---

## How the Code Fits Together

`src/main.cpp` starts `ATMSystem`, which owns `Bank`, `ATM`, and `FileManager`.
- For **session, cash, and withdrawal** actions (`login`, `logout`, `withdraw`, `refill`, `getCash`, `printReceipt`), `ATMSystem` talks to `ATM` (which delegates account updates to `Bank`).
- For **account-level** actions (`deposit`, `transfer`, `getMiniStatement`, `createCustomer`, `setCardBlocked`, `findAccount`, `getAllTransactions`), `ATMSystem` talks directly to `Bank`.
- `FileManager` loads and saves `Bank` and `ATM` state to CSV files and returns `bool` to report success or failure.

See [docs/architecture/architecture.md](docs/architecture/architecture.md) for the full architecture diagram and data flow.

---

## Implemented vs. In Development

- **Implemented now (`ATM-30`):** Folder structure, shared C++14 headers aligned with the Class Diagram, basic constructors and getters, minimal `ATMSystem::run()` startup check, and working C++14 `Makefile` + GitHub Actions CI build.
- **Still in development:** Customer/admin authentication (`ATM-21`), account lifecycle management (`ATM-22`), balance inquiry & transaction receipts (`ATM-23`), cash deposit (`ATM-24`), cash withdrawal & limits (`ATM-25`), internal transfer (`ATM-26`), transaction history (`ATM-27`), CSV storage & failure handling (`ATM-28`, `ATM-29`), console menus & input validation (`ATM-31`), and full integration/testing (`ATM-32`–`ATM-36`).

---

## Prerequisites, Build & Run

### Prerequisites
- A C++14-compliant `g++` compiler (e.g., GCC on Linux/macOS or MSYS2/MinGW-w64 on Windows).
- GNU Make (`make` on Linux/macOS/Git Bash, or `mingw32-make` on Windows PowerShell/CMD).

### Quick Run (One Command, Like `npm run dev`)
- **Windows (CMD / PowerShell):** `dev` (or `.\dev.bat run`)
- **Git Bash / Linux / macOS:** `./dev.sh` (or `./dev.sh run`)

### Linux / macOS / Git Bash (`make`)
```bash
make clean && make
./atm
```

### Windows (PowerShell / CMD with MinGW)
```powershell
mingw32-make clean
mingw32-make
.\atm.exe
```

### Testing
```bash
make test
```
Automated unit tests are not configured yet; manual test cases are tracked in [tests/test-cases.md](tests/test-cases.md).

---

## Before Starting a Task

Read these three documents first (in order):
1. **[docs/TEAM-WORK.md](docs/TEAM-WORK.md)** — Find your Jira tasks, assigned files, and dependencies on teammates.
2. **[docs/architecture/architecture.md](docs/architecture/architecture.md)** and **[docs/architecture/design-decisions.md](docs/architecture/design-decisions.md)** — Understand how the classes fit together and which UML conflicts are already resolved.
3. **[docs/requirements/functional-requirements.md](docs/requirements/functional-requirements.md)** and **[docs/uml/use-case/use-case-diagram.md](docs/uml/use-case/use-case-diagram.md)** — Check the exact rules and acceptance criteria for your feature.

---

## Contributing & Documentation Map

- Never commit or push directly to `main`. Branch from `main` using `feat/<desc>`, `fix/<desc>`, `docs/<desc>`, `test/<desc>`, or `refactor/<desc>`, verify `make clean && make` locally, and open a Pull Request referencing your Jira ID.
- **Quick Git helpers** (same `dev` script):
  - Sync safely with `origin/main`: `dev sync` (`.\dev.bat sync` / `./dev.sh sync`)
  - Commit safely (blocks `main`, formats Conventional Commits): `dev commit` (`.\dev.bat commit` / `./dev.sh commit`)
- Coordinate with the team before modifying public signatures in shared `.h` files.

### Key Links
- [Team Responsibilities & Dependencies](docs/TEAM-WORK.md)
- [System Architecture](docs/architecture/architecture.md) · [Design Decisions](docs/architecture/design-decisions.md)
- [Requirements](docs/requirements/README.md) · [Class Diagram](docs/uml/class/README.md) · [Use Cases](docs/uml/use-case/use-case-diagram.md) · [Activity Diagrams](docs/uml/activity/README.md) · [Sequence Diagrams](docs/uml/sequence/README.md)
- [Contributing Guide](CONTRIBUTING.md) · [Git Workflow](docs/engineering/git-workflow.md) · [C++14 Standards](docs/engineering/development-standards.md) · [Testing Strategy](docs/engineering/testing-strategy.md)
