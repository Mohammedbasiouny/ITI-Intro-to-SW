# Team Ownership & Integration Map

> **Source of Truth:** Task assignments, statuses, due dates, and detailed acceptance criteria are maintained live in Jira ([atm-iti.atlassian.net — Board 2](https://atm-iti.atlassian.net/jira/software/projects/ATM/boards/2)). This document summarizes how each developer's Jira tasks connect to the C++14 codebase (snapshot: 2026-12-29; code-completion deadline: January 10, 2027).

---

## Abdelrahman Ataa — Foundation, Integration, Verification & Delivery

- **Active & Upcoming Jira Issues:**
  - `ATM-30` *(In Progress, due 2027-01-03)* — Create C++14 project skeleton and agreed interfaces
  - `ATM-32` *(To Do, due 2027-01-09)* — Integrate services, models, and persistence
  - `ATM-35` *(To Do, due 2027-01-10)* — Fix defects and perform regression testing
  - `ATM-36` *(To Do, due 2027-01-10)* — Perform final acceptance and clean-build verification
  - `ATM-38`, `ATM-39`, `ATM-40` *(To Do, due 2027-01-10)* — Final README, AI usage log, release `v1.0.0`
- **Completed:** `ATM-12`, `ATM-15`, `ATM-16`, `ATM-20`, `ATM-37`
- **Codebase Touchpoints:** Shared `.h` contracts across `src/`, `src/main.cpp`, `Makefile`, `src/ui/ATMSystem.*` (integration wiring in `ATM-32`), and docs.
- **Dependencies:** All feature tasks (`ATM-21`–`ATM-29`, `ATM-31`) depend on `ATM-30`; `ATM-32` integrates everyone's completed modules before `ATM-34`–`ATM-36`.

---

## Ola Muhammed — Requirements, Balance Inquiry & Transaction Model

- **Active & Upcoming Jira Issues:**
  - `ATM-14` *(In Review, due 2027-01-01)* — Create user stories and acceptance criteria
  - `ATM-23` *(In Progress, due 2027-01-06)* — Implement balance inquiry and transaction model
- **Completed:** `ATM-13`
- **Codebase Touchpoints:** `src/models/Transaction.{h,cpp}` (`Transaction`, `TransactionType`, `toReceipt()`), `src/models/Account.{h,cpp}` (`getBalance()`, `getBasicInfo()` if scoped), and balance lookup wiring.
- **Dependencies:** Depends on `ATM-30` interfaces. `ATM-24` (Ahmed), `ATM-25` (Ahmed), `ATM-26` (Mohamed), `ATM-27` (Eyad), and `ATM-28` (Ahmed) all create, read, or store `Transaction` objects.

---

## Ahmed — Deposit, Withdrawal, File Persistence & Test Design

- **Active & Upcoming Jira Issues:**
  - `ATM-24` *(In Progress, due 2027-01-07)* — Implement cash deposit
  - `ATM-25` *(In Progress, due 2027-01-07)* — Implement cash withdrawal and limits
  - `ATM-28` *(To Do, due 2027-01-07)* — Implement account and transaction file storage
  - `ATM-29` *(To Do, due 2027-01-08)* — Verify persistence and failure handling
  - `ATM-33` *(To Do, due 2027-01-05)* — Prepare ten required test case designs (`tests/test-cases.md`)
- **Completed:** `ATM-17` (Class Diagram)
- **Codebase Touchpoints:**
  - `src/models/Account.cpp` (`deposit`, `debit`, `canWithdraw`)
  - `src/services/Bank.cpp` (`deposit`, `withdraw`)
  - `src/services/ATM.cpp` (`withdraw`, `refill`, `getCash`, `printReceipt`)
  - `src/storage/FileManager.{h,cpp}` (`load`, `save`) and `data/*.csv`
- **Dependencies:** Depends on `ATM-30` interfaces, `ATM-23` (`Transaction` model from Ola), and `ATM-21` (`ATM::login` / active `currentCardNo` from Eyad). Coordinate with Abdelrahman (`ATM-32`) on `Bank`/`ATM` persistence accessors for `FileManager`.

---

## Eyad Sameh — Authentication, Transaction History, Console UI & Test Execution

- **Active & Upcoming Jira Issues:**
  - `ATM-21` *(In Progress, due 2027-01-05)* — Implement customer and admin authentication
  - `ATM-27` *(To Do, due 2027-01-08)* — Implement transaction history retrieval
  - `ATM-31` *(To Do, due 2027-01-08)* — Implement console menus and input validation
  - `ATM-34` *(To Do, due 2027-01-09)* — Execute functional and negative test cases
- **Completed:** `ATM-18` (Four Activity Diagrams)
- **Codebase Touchpoints:**
  - `src/models/Card.cpp` (`verifyPin`, `changePin`, `resetFailedAttempts`, `setBlocked`)
  - `src/models/Admin.cpp` (`authenticate`)
  - `src/services/ATM.cpp` (`login`, `logout`)
  - `src/services/Bank.cpp` (`authenticateAdmin`, `findCard`, `findAccountByCard`, `getMiniStatement`, `getAllTransactions`)
  - `src/ui/ATMSystem.cpp` (`run`, `loginCustomer`, `loginAdmin`, `customerMenu`, `adminMenu`, `readHiddenPin`, `readValidAmount`)
- **Dependencies:** Depends on `ATM-30` interfaces, `ATM-23` (`Transaction` for `ATM-27`), and `ATM-33` (Ahmed's test cases for `ATM-34`). `ATM-31` feeds into `ATM-32` integration.

---

## Mohamed — Account Lifecycle Management & Internal Transfers

- **Active & Upcoming Jira Issues:**
  - `ATM-22` *(In Progress, due 2027-01-05)* — Implement account lifecycle management
  - `ATM-26` *(To Do, due 2027-01-07)* — Implement internal account transfer
- **Completed:** `ATM-19` (Two Sequence Diagrams)
- **Codebase Touchpoints:**
  - `src/services/Bank.cpp` (`createCustomer`, `findAccount`, `setCardBlocked`, `transfer`)
  - `src/models/Account.cpp` (`debit`, `deposit`, `getBasicInfo` — coordinate shared `Account.cpp` edits with Ahmed)
  - `src/models/Customer.cpp` & `src/models/Card.cpp` (card blocking state)
- **Dependencies:** Depends on `ATM-30` interfaces and `ATM-23` (`Transaction` for recording transfers in `ATM-26`). Coordinate `Bank.cpp` and `Account.cpp` edits with Ahmed (`ATM-24`, `ATM-25`) and Eyad (`ATM-21`) to minimize merge conflicts.

---

## Shared Files Requiring Coordination

Because multiple teammates edit these files, pull `main` frequently and coordinate before changing any `.h` signature:
- `src/services/Bank.cpp` — Mohamed (`ATM-22`, `ATM-26`), Ahmed (`ATM-24`, `ATM-25`), Eyad (`ATM-21`, `ATM-27`), Abdelrahman (`ATM-32`).
- `src/services/ATM.cpp` — Eyad (`ATM-21`), Ahmed (`ATM-25`), Abdelrahman (`ATM-32`).
- `src/models/Account.cpp` — Ola (`ATM-23`), Ahmed (`ATM-24`, `ATM-25`), Mohamed (`ATM-22`, `ATM-26`).
