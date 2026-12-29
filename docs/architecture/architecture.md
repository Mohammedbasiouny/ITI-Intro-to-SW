# System Architecture

## 1. System Overview

The **ATM Banking System** is an educational C++14 console application simulating a small bank and an ATM terminal.

- **What it does (planned scope):** Customer authentication (card + 4-digit PIN, 3-attempt card block), balance inquiry, deposit, withdrawal (multiples of 100 EGP, 8,000 EGP/day limit, ATM cash check), internal transfer, PIN change, 5-item mini statement, account info, transaction receipts, Bank Admin management (create accounts/cards, block/unblock cards, refill/view ATM cash, search accounts, view all transactions), and local CSV persistence.
- **What it does not do:** Real banking network communication, real money handling, physical ATM hardware, databases, or multi-user concurrency.
- **Current state (`ATM-30`):** Compiling C++14 skeleton and shared interfaces only. Constructors, basic getters, and minimal startup wiring are present; feature methods throw `std::logic_error("TODO ...")` until implemented in their assigned Jira tasks.

---

## 2. Project Structure

- `src/models/` — Core domain data types (`User`, `Customer`, `Admin`, `Account`, `Card`, `Transaction`, `TransactionType`). No console menus or CSV file I/O.
- `src/services/` — Business rules and session coordination (`Bank`, `ATM`).
- `src/storage/` — Local CSV persistence (`FileManager`) reading and writing files under `data/`.
- `src/ui/` — Console interface and application entry controller (`ATMSystem`).
- `src/main.cpp` — Minimal entry point constructing `ATMSystem("data")` and calling `run()`.

---

## 3. Main Classes and Responsibilities

- **`User` (abstract), `Customer`, `Admin` (`src/models/`):** Identity hierarchy. `Customer` links to an account via `accountNumber`; `Admin` holds admin credentials and `authenticate()`.
- **`Card` (`src/models/`):** Owned 1:1 by `Account`. Holds card number, PIN, failed attempt count, and blocked state; owns PIN verification and PIN change rules.
- **`Account` (`src/models/`):** Holds account number, balance, 1:1 `Card`, and daily withdrawal tracking (`withdrawnToday`, `lastWithdrawDate`).
- **`Transaction` & `TransactionType` (`src/models/`):** Records a completed `WITHDRAWAL`, `DEPOSIT`, or `TRANSFER` and formats receipts (`toReceipt()`).
- **`Bank` (`src/services/`):** Owns `accounts`, `customers`, `admins`, and `transactions`. Owns account-level operations (`deposit`, `withdraw`, `transfer`, `getMiniStatement`, `getAllTransactions`, `createCustomer`, `setCardBlocked`, `authenticateAdmin`, and lookups).
- **`ATM` (`src/services/`):** Holds `availableCash`, `currentCardNo`, and a reference to `Bank`. Owns customer card login/logout, ATM cash checks/refills, cash withdrawal coordination, and `printReceipt()`.
- **`FileManager` (`src/storage/`):** Loads and saves `Bank` and `ATM` state under `data/`, returning `bool` to report success or failure.
- **`ATMSystem` (`src/ui/`):** Owns `Bank`, `ATM`, and `FileManager`. Runs the console menu loop, validates input, masks PINs, and delegates operations to `ATM` and `Bank`.

---

## 4. Component Relationships

```mermaid
flowchart TD
    Main["main.cpp"] --> UI["ATMSystem (src/ui/)"]
    UI --> ATM["ATM (src/services/)"]
    UI --> Bank["Bank (src/services/)"]
    UI --> Storage["FileManager (src/storage/)"]
    ATM --> Bank
    Storage -. "loads / saves" .-> Bank
    Storage -. "loads / saves" .-> ATM
    Bank --> Models["Account, Card, Customer, Admin, Transaction (src/models/)"]
```

---

## 5. Execution Flow (Target Runtime Flow)

1. **Startup:** `main()` creates `ATMSystem("data")` and calls `run()`. `ATMSystem` calls `files.load(bank, atm)` to restore persisted state.
2. **Authentication:** Customer enters card number and masked PIN -> `ATMSystem` calls `atm.login(cardNo, pin)` -> `ATM` looks up the card via `Bank` and verifies PIN via `Card::verifyPin()`. Admin login delegates to `Bank::authenticateAdmin()`.
3. **Operations:**
   - Withdrawal: `ATMSystem` -> `atm.withdraw(amount)` -> checks `availableCash`, resolves account via `bank.findAccountByCard()`, delegates account debit/limit checks to `bank.withdraw()`, deducts `availableCash`, and prints receipt.
   - Deposit / Transfer / Mini Statement / Balance: `ATMSystem` resolves the active account using `atm.getCurrentCardNo()` and `bank.findAccountByCard()`, then calls `Bank` directly.
   - Admin operations: `ATMSystem` calls `Bank` (`createCustomer`, `setCardBlocked`, `findAccount`, `getAllTransactions`) and `ATM` (`refill`, `getCash`).
4. **Persistence:** After state-changing operations and on exit, `ATMSystem` calls `files.save(bank, atm)` and handles `false` returns safely without reporting false success (`NFR04`, `ATM-29`).

*(In the current `ATM-30` skeleton, `ATMSystem::run()` only prints the initial ATM cash status and exits cleanly without calling unimplemented stubs.)*

---

## 6. Data Flow

- **Balances:** Stored in `Account::balance` inside `Bank::accounts`; mutated only after all validations pass (`FR17`, `NFR04`).
- **Cards:** Owned by `Account::card`; failed PIN attempts and blocked state persist across restarts (`NFR05`).
- **Transactions:** Appended to `Bank::transactions` only on successful money operations (`FR04`–`FR06`, Business Rule 9).
- **ATM Cash:** Tracked in `ATM::availableCash`; decreased only by successful withdrawals and increased only by Admin `ATM::refill()` (deposits do not modify ATM cash).

---

## 7. Persistence & Data Model (ERD)

`FileManager` loads and saves local CSV files in `data/` (`data/accounts.csv`, `data/transactions.csv`, plus any agreed ATM cash / admin storage). `load()` and `save()` return `bool` so missing files, malformed rows, or write failures are surfaced cleanly (`NFR05`, `ATM-28`, `ATM-29`).

```mermaid
erDiagram
    CUSTOMER {
        int id PK
        string name
        string accountNumber FK,UK "1:1 link to Account"
    }

    ACCOUNT {
        string accountNumber PK
        double balance
        double withdrawnToday
        string lastWithdrawDate "YYYY-MM-DD"
    }

    CARD {
        string cardNumber PK
        string accountNumber FK,UK "Owned 1:1 by Account"
        string pin "4 digits"
        int failedAttempts "0..3"
        bool blocked
    }

    TRANSACTION {
        int id PK
        string type "WITHDRAWAL | DEPOSIT | TRANSFER"
        double amount
        string dateTime
        string sourceAcc FK "Account.accountNumber"
        string targetAcc FK "Nullable; used for TRANSFER"
    }

    ADMIN {
        int id PK
        string name
        string username UK
        string password
    }

    ATM_STATE {
        double availableCash "Persisted ATM cash balance"
    }

    CUSTOMER ||--|| ACCOUNT : "holds"
    ACCOUNT ||--|| CARD : "owns"
    ACCOUNT ||--o{ TRANSACTION : "source (sourceAcc)"
    ACCOUNT |o--o{ TRANSACTION : "target (targetAcc)"
```

---

## 8. Key Design Decisions

- **No duplicate `ATM` wrappers:** `Bank` owns account-level operations (`deposit`, `transfer`, `getMiniStatement`) while `ATM` owns session/cash operations (`login`, `logout`, `withdraw`, `refill`, `getCash`, `printReceipt`). `ATM::getCurrentCardNo()` and `Bank::findAccountByCard()` connect them cleanly.
- **Defaulted `Bank::createCustomer` arguments:** Supports both the 2-argument Class Diagram call and `UC11`/`ATM-22` optional initial balance and custom account/card numbers.
- **`bool` return on `FileManager::load`/`save`:** Satisfies `NFR04` and `ATM-29` without introducing custom exceptions, global error state, or `friend` classes.
- **Non-silent `TODO` stubs:** Unimplemented methods throw `std::logic_error("TODO ...")` during the skeleton phase; feature owners replace them with normal return logic.

See [design-decisions.md](design-decisions.md) for full details and UML conflict resolutions.

---

## 9. Known Limitations and Pending Team Decisions

### Confirmed Current Limitations (`ATM-30`)
- All banking workflows, authentication, menus, masked PIN input (`NFR03`), and CSV persistence are still unimplemented `TODO` stubs.
- Automated unit tests are not yet configured (`make test` prints a placeholder message).
- Exported `.png` images for Deposit and Withdraw activity diagrams need re-export from their updated `.drawio` sources.

### Pending Team Decisions
- **CSV schema & `FileManager` access to `Bank`/`ATM` internals** (`ATM-28`, `ATM-29`, `ATM-32`): Decide the exact CSV columns (including ATM cash and admin credentials) and minimal persistence accessors on `Bank`/`ATM`.
- **Error-message convention** (`NFR01`, `ATM-31`, `ATM-32`): Agree on how `Bank`/`ATM` communicate specific failure reasons to `ATMSystem` (e.g., `getLastError()`, error enum, or status string).
- **`ATM::refill` / `Bank::setCardBlocked` failure reporting:** Currently `void` per Class Diagram; confirm whether `bool` is needed for invalid refill amounts (`UC13`) or missing cards (`UC12`).
