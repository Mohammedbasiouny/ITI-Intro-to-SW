# ATM Banking System

A C++ console-based **ATM Banking System** developed for the ITI Software Engineering course. It models core banking operations—user authentication, account management, deposits, withdrawals, transfers, and transaction logging—with CSV-based persistence.

## Project Structure

```text
ATM-Banking-System/
├── docs/
│   ├── requirements/
│   │   ├── project-overview.md
│   │   ├── functional-requirements.md
│   │   ├── non-functional-requirements.md
│   │   ├── use-cases.md
│   │   └── glossary.md
│   ├── uml/
│   │   ├── use-case/
│   │   ├── class/
│   │   ├── activity/
│   │   └── sequence/
│   ├── testing/
│   │   ├── test-plan.md
│   │   └── test-cases.md
│   ├── architecture/
│   │   ├── architecture.md
│   │   └── design-decisions.md
│   └── ai-usage.md
├── src/
│   ├── models/
│   │   ├── User.h / User.cpp
│   │   ├── Customer.h / Customer.cpp
│   │   ├── Admin.h / Admin.cpp
│   │   ├── BankAccount.h / BankAccount.cpp
│   │   └── Transaction.h / Transaction.cpp
│   ├── services/
│   │   ├── Bank.h / Bank.cpp
│   │   ├── ATM.h / ATM.cpp
│   │   └── AuthenticationService.h / AuthenticationService.cpp
│   ├── storage/
│   │   └── FileStorage.h / FileStorage.cpp
│   ├── ui/
│   │   └── ConsoleUI.h / ConsoleUI.cpp
│   └── main.cpp
├── data/
│   ├── accounts.csv
│   └── transactions.csv
├── tests/
│   └── test-cases.md
├── .gitignore
├── Makefile
└── README.md
```

## Components

- **Models (`src/models/`)**: Core domain entities (`User`, `Customer`, `Admin`, `BankAccount`, `Transaction`).
- **Services (`src/services/`)**: Business logic for banking operations (`Bank`), ATM session workflows (`ATM`), and credential verification (`AuthenticationService`).
- **Storage (`src/storage/`)**: CSV file persistence (`FileStorage`) backed by `data/accounts.csv` and `data/transactions.csv`.
- **UI (`src/ui/`)**: Interactive command-line interface (`ConsoleUI`).

## Build & Run

Using `make`:

```bash
make
./atm
```

To clean build artifacts:

```bash
make clean
```

## Documentation

- **Requirements**: [docs/requirements/project-overview.md](docs/requirements/project-overview.md)
- **Architecture**: [docs/architecture/architecture.md](docs/architecture/architecture.md)
- **Testing**: [docs/testing/test-plan.md](docs/testing/test-plan.md) & [tests/test-cases.md](tests/test-cases.md)
