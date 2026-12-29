# ATM Banking System

A C++14 console-based **ATM Banking System** developed for the ITI Software Engineering course by a 5-person team using Jira and GitHub.

> **Project Status:** Repository structure, C++14 class skeleton, shared interfaces, and CI/CD are set up. Feature implementations (`TODO` stubs) and CSV data (`data/`) are awaiting team implementation.

## Planned Scope & Features

- **Authentication:** PIN-based customer and admin login (`ATM`, `Bank`).
- **Customer Operations:** Balance inquiry, cash deposit, cash withdrawal, fund transfer, and transaction history.
- **Admin Operations:** Account management and system oversight.
- **Persistence:** CSV-backed storage (`data/accounts.csv`, `data/transactions.csv`) via `FileManager`.

## Technology

- **Language:** C++14 (`-std=c++14`)
- **Build:** `Makefile` (`g++` with `-Wall -Wextra -Wpedantic`)
- **CI:** GitHub Actions (`.github/workflows/ci.yml`)
- **Project Management:** Jira + GitHub Pull Requests

## Repository Structure

```text
ATM-Banking-System/
├── .github/
│   ├── ISSUE_TEMPLATE/
│   ├── workflows/ci.yml
│   └── pull_request_template.md
├── docs/
│   ├── architecture/          # System architecture & design decisions
│   ├── engineering/           # Git workflow, C++14 standards, testing strategy
│   ├── requirements/          # Overview, FR/NFR, glossary, requirements PDF
│   ├── testing/               # Test plan & test cases
│   └── uml/                   # Use-case, class, activity, sequence diagrams
├── src/
│   ├── models/                # User, Customer, Admin, Account, Card, Transaction
│   ├── services/              # Bank, ATM
│   ├── storage/               # FileManager (CSV I/O)
│   ├── ui/                    # ATMSystem
│   └── main.cpp
├── data/                      # accounts.csv, transactions.csv
├── tests/                     # Test cases & future automated tests
├── CONTRIBUTING.md
├── Makefile
└── README.md
```

## Build & Run

**Linux / macOS / Git Bash:**
```bash
make clean && make
./atm
```

**Windows (PowerShell / CMD with MinGW):**
```powershell
mingw32-make clean
mingw32-make
.\atm.exe
```

## Testing

```bash
make test
```

> **Current Limitation:** Automated unit tests are not yet implemented. Manual test cases are tracked in [tests/test-cases.md](tests/test-cases.md) and [docs/testing/test-cases.md](docs/testing/test-cases.md).

## Contribution & Branching Policy

- **`main`**: Protected, stable branch. Never commit or push directly to `main`.
- **`organization`**: Project coordination workspace (not a development integration branch).
- **Feature branches**: Branch from `main` using `feat/<desc>`, `fix/<desc>`, `docs/<desc>`, `test/<desc>`, or `refactor/<desc>`.
- **Pull Requests**: Every change requires a PR targeting `main`, passing CI, and at least one teammate's review.

See [CONTRIBUTING.md](CONTRIBUTING.md) and [docs/engineering/git-workflow.md](docs/engineering/git-workflow.md) for step-by-step instructions.

## Documentation Navigation

- [Contributing Guide](CONTRIBUTING.md)
- [Git Workflow & Agile Process](docs/engineering/git-workflow.md)
- [C++14 Development Standards](docs/engineering/development-standards.md)
- [Testing Strategy](docs/engineering/testing-strategy.md)
- [Requirements](docs/requirements/README.md)
- [Class Diagram](docs/uml/class/README.md)
- [Use Case Diagram & Specification](docs/uml/use-case/use-case-diagram.md)
- [Sequence Diagrams](docs/uml/sequence/README.md)
- [Architecture](docs/architecture/README.md)
- [Testing Docs](docs/testing/README.md)
