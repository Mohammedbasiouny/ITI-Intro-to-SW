# ATM & Banking Simulation System: Use Case Specification & Diagram

- **Diagram Image:** [use-case-diagram.png](use-case-diagram.png)
- **Editable Source:** [use-case-diagram.drawio](use-case-diagram.drawio)
- **Authoritative Requirements:** [ATM & Banking System Requirements.pdf](../../requirements/ATM%20%26%20Banking%20System%20Requirements.pdf)

![ATM & Banking Simulation System Use Case Diagram](use-case-diagram.png)

---

## 1. Purpose and Scope

This document is the **single unified Use Case Specification** for the **ATM & Banking Simulation System**. It defines all actors, detailed use-case flows (`UC01`–`UC19`), UML relationships, full requirements traceability (`FR01`–`FR19`), and resolved design decisions.

- **In Scope:** Customer ATM operations and Bank Admin operations in a C++14 console simulation backed by CSV file persistence.
- **Out of Scope:** Real banking networks, real money, and physical ATM hardware (card reader, cash dispenser, receipt printer). No external system or hardware actor is shown.
- **Related Documents:** [Project Overview](../../requirements/project-overview.md) · [Functional Requirements](../../requirements/functional-requirements.md) · [Non-Functional Requirements](../../requirements/non-functional-requirements.md) · [Glossary](../../requirements/glossary.md) · [Sequence Diagrams](../sequence/README.md)

---

## 2. Actors

| Actor | Type | Responsibilities |
| :--- | :--- | :--- |
| **Customer** | Primary | Holds an account and a card. Logs in, performs daily ATM transactions, views account details and mini statement, changes PIN, and logs out. |
| **Bank Admin** | Primary | Logs in with administrator credentials, creates customer accounts and issues cards, blocks/unblocks cards, refills and views ATM cash, searches accounts, views all system transactions, and logs out. |

> **UML Modeling Note:** There are no secondary actors. The requirements PDF lists `"System"` as the responsible entity for `FR02`, `FR09`, and `FR17`. Because UML actors reside outside the system boundary, these automated behaviors are modeled inside the system boundary as `UC16`, `UC18`, and `UC17`.

---

## 3. Use Case Summary (`UC01`–`UC19`)

| ID | Use Case Name | Primary Actor(s) | Related FRs |
| :--- | :--- | :--- | :--- |
| **UC01** | Customer Login | Customer | FR01 |
| **UC02** | Check Account Balance | Customer | FR03 |
| **UC03** | Withdraw Cash | Customer | FR04, FR09, FR17 |
| **UC04** | Deposit Money | Customer | FR05, FR09, FR17 |
| **UC05** | Transfer Money | Customer | FR06, FR09, FR17 |
| **UC06** | Change PIN | Customer | FR07 |
| **UC07** | View Mini Statement | Customer | FR08 |
| **UC08** | View Account Information | Customer | FR16 |
| **UC09** | Log Out | Customer, Bank Admin | FR10 |
| **UC10** | Admin Login | Bank Admin | FR11 |
| **UC11** | Create Account & Issue Card | Bank Admin | FR12 |
| **UC12** | Block / Unblock Card | Bank Admin | FR13 |
| **UC13** | Refill & View ATM Cash | Bank Admin | FR14, FR18 |
| **UC14** | View All Transactions | Bank Admin | FR15 |
| **UC15** | Search Customer Account | Bank Admin | FR19 |
| **UC16** | Block Card *(extends UC01)* | Customer (via UC01) | FR02 |
| **UC17** | Validate Transaction *(included by UC19)* | Customer (via UC19) | FR17 |
| **UC18** | Display Receipt *(included by UC19)* | Customer (via UC19) | FR09 |
| **UC19** | *Perform Money Transaction* *(abstract)* | Customer (via UC03–UC05) | FR09, FR17 |

*Note: All use cases except `UC01` and `UC10` require an authenticated session as a precondition, so login is not drawn as an `«include»` arrow.*

---

## 4. Detailed Use Case Specifications

### Customer Use Cases

#### UC01: Customer Login
- **Actor:** Customer
- **FRs / NFRs:** FR01, FR02 (via UC16), NFR03, NFR05, NFR09
- **Preconditions:** Customer has an issued card number and 4-digit PIN; card is not blocked.
- **Main Flow:**
  1. Customer enters card number.
  2. System verifies the card exists and is not blocked.
  3. Customer enters 4-digit PIN (masked input, NFR03).
  4. System verifies PIN, resets failed PIN attempt counter to `0`, persists the update, and displays the Customer menu.
- **Alternative Flows:**
  - *Card not found:* System displays `"Invalid card"` and ends the login attempt.
  - *Card already blocked:* System displays `"Card is blocked. Contact the bank"` and denies login.
  - *Incorrect PIN (< 3 consecutive attempts):* System increments and persists failed attempt counter and displays `"Incorrect PIN"`.
  - *3rd consecutive incorrect PIN:* Triggers **UC16 (Block Card)** at extension point *PIN rejected*.
- **Postconditions:** Customer session is active (on success), or card is blocked and persisted (on 3rd failure).

#### UC02: Check Account Balance
- **Actor:** Customer
- **FRs:** FR03
- **Preconditions:** Customer is logged in.
- **Main Flow:** Customer selects balance inquiry; System displays the current account balance.
- **Postconditions:** No account state is modified.

#### UC03: Withdraw Cash *(specializes UC19)*
- **Actor:** Customer
- **FRs / NFRs:** FR04, FR09, FR17, NFR04, NFR05, NFR08, NFR09
- **Sequence Diagram:** [atm_cash_withdrawal.svg](../sequence/atm_cash_withdrawal.svg)
- **Preconditions:** Customer is logged in.
- **Main Flow:**
  1. Customer selects withdrawal and enters amount.
  2. System executes **UC17 (Validate Transaction)**: amount > 0, multiple of 100 EGP, `withdrawnToday + amount <= 8,000 EGP`, `amount <= account balance`, and `amount <= ATM available cash`.
  3. System deducts amount from account balance and ATM cash, persists both, and records the withdrawal transaction.
  4. System dispenses cash (simulated) and executes **UC18 (Display Receipt)**.
- **Alternative Flows:**
  - *Validation fails:* System shows a clear error message and leaves balances and transaction records unchanged (NFR04).
  - *Persistence fails:* System rolls back balance, ATM cash, and transaction record and displays an error message.
- **Postconditions:** Account balance and ATM cash decreased by `amount`; transaction persisted; receipt displayed.

#### UC04: Deposit Money *(specializes UC19)*
- **Actor:** Customer
- **FRs / NFRs:** FR05, FR09, FR17, NFR04, NFR05, NFR08, NFR09
- **Preconditions:** Customer is logged in.
- **Main Flow:**
  1. Customer selects deposit and enters amount.
  2. System executes **UC17 (Validate Transaction)**: amount > 0.
  3. System adds amount to account balance, persists the update, and records the deposit transaction.
  4. System executes **UC18 (Display Receipt)**.
- **Alternative Flow:** If amount ≤ 0 or invalid input, System displays an error and leaves balance unchanged.
- **Postconditions:** Account balance increased by `amount`; transaction persisted; receipt displayed.

#### UC05: Transfer Money *(specializes UC19)*
- **Actor:** Customer
- **FRs / NFRs:** FR06, FR09, FR17, NFR04, NFR05, NFR08, NFR09
- **Sequence Diagram:** [atm_fund_transfer.svg](../sequence/atm_fund_transfer.svg)
- **Preconditions:** Customer is logged in.
- **Main Flow:**
  1. Customer selects transfer and enters destination account number and amount.
  2. System executes **UC17 (Validate Transaction)**: amount > 0, destination account exists, destination ≠ source account, and `amount <= source balance`.
  3. System atomically debits source account, credits destination account, persists both accounts, and records the transfer transaction.
  4. System executes **UC18 (Display Receipt)**.
- **Alternative Flows:**
  - *Validation fails:* System displays an error and modifies no balances.
  - *Persistence fails:* System restores the pre-transfer snapshot of both accounts, removes any partial transaction record, and displays an error.
- **Postconditions:** Source debited, destination credited, transaction recorded for both accounts, receipt displayed.

#### UC06: Change PIN
- **Actor:** Customer
- **FRs / NFRs:** FR07, NFR03, NFR05, NFR09
- **Preconditions:** Customer is logged in.
- **Main Flow:**
  1. Customer enters current PIN (masked) and System verifies it.
  2. Customer enters new 4-digit PIN (masked).
  3. System validates the new PIN is exactly 4 numeric digits and differs from the old PIN.
  4. System updates and persists the new PIN and confirms success.
- **Alternative Flow:** If current PIN is wrong, or new PIN is not 4 digits or matches the old PIN, System rejects the change and keeps the old PIN.
- **Postconditions:** New PIN is saved and required on future logins.

#### UC07: View Mini Statement
- **Actor:** Customer
- **FRs:** FR08
- **Preconditions:** Customer is logged in.
- **Main Flow:** Customer selects mini statement; System displays up to the last 5 transactions involving the customer's account (most recent first), including incoming and outgoing transfers.
- **Alternative Flow:** If no transactions exist yet, System displays a message indicating no transactions found.
- **Postconditions:** No account state is modified.

#### UC08: View Account Information
- **Actor:** Customer
- **FRs:** FR16
- **Preconditions:** Customer is logged in.
- **Main Flow:** Customer selects account information; System displays account number, customer name, card number, card status (`Active`/`Blocked`), and current balance (never displays the PIN).
- **Postconditions:** No account state is modified.

---

### Shared Use Case

#### UC09: Log Out
- **Actor:** Customer, Bank Admin *(either actor independently)*
- **FRs:** FR10
- **Preconditions:** Customer or Bank Admin is logged in.
- **Main Flow:** User selects log out; System clears the active session (simulating card ejection for customers) and returns to the initial menu.
- **Postconditions:** No active session remains.

---

### Bank Admin Use Cases

#### UC10: Admin Login
- **Actor:** Bank Admin
- **FRs / NFRs:** FR11, NFR09
- **Preconditions:** Admin has valid administrator credentials.
- **Main Flow:** Admin enters username and masked password; System verifies credentials and opens the Bank Admin menu.
- **Alternative Flow:** On invalid credentials, System displays an error; after 3 consecutive failed attempts in a session, System returns to the initial welcome menu.
- **Postconditions:** Admin session is active.

#### UC11: Create Account & Issue Card
- **Actor:** Bank Admin
- **FRs / NFRs:** FR12, NFR05, NFR09
- **Preconditions:** Bank Admin is logged in.
- **Main Flow:** Admin enters customer name, initial balance (≥ 0), unique account number and card number (or system-generated), and initial 4-digit PIN; System creates the account, issues the linked card (1:1), persists to file, and displays confirmation.
- **Alternative Flow:** If inputs are invalid or account/card number already exists, System rejects creation with an error message.
- **Postconditions:** New active customer account and card are persisted.

#### UC12: Block / Unblock Card
- **Actor:** Bank Admin
- **FRs / NFRs:** FR13, NFR05
- **Preconditions:** Bank Admin is logged in.
- **Main Flow:** Admin locates a customer card/account and toggles or sets its status to `Blocked` or `Active` (unblocked). When unblocking, System also resets the card's failed PIN attempt counter to `0` and persists the change.
- **Alternative Flow:** If card/account is not found, System displays an error.
- **Postconditions:** Updated card status is persisted.

#### UC13: Refill & View ATM Cash
- **Actor:** Bank Admin
- **FRs / NFRs:** FR14, FR18, NFR05, NFR09
- **Preconditions:** Bank Admin is logged in.
- **Main Flow:** Admin views the current remaining cash available in the ATM (`FR18`) and/or enters a positive refill amount (`FR14`) to add to the ATM cash balance; System persists the updated ATM cash balance.
- **Alternative Flow:** If refill amount ≤ 0 or invalid, System rejects the refill without modifying ATM cash.
- **Postconditions:** ATM cash balance reflects any refill and is persisted.

#### UC14: View All Transactions
- **Actor:** Bank Admin
- **FRs:** FR15
- **Preconditions:** Bank Admin is logged in.
- **Main Flow:** Admin selects transaction log; System displays all recorded transactions across all accounts.
- **Postconditions:** No system state is modified.

#### UC15: Search Customer Account
- **Actor:** Bank Admin
- **FRs / NFRs:** FR19, NFR09
- **Preconditions:** Bank Admin is logged in.
- **Main Flow:** Admin enters an account number; System searches stored accounts and displays the matching customer account details (account number, customer name, card number, card status, balance).
- **Alternative Flow:** If no matching account exists, System displays `"Account not found"`.
- **Postconditions:** No system state is modified.

---

### Internal / Shared System Use Cases (`UC16`–`UC19`)

#### UC16: Block Card *(«extend» UC01)*
- **FRs / NFRs:** FR02, NFR05
- **Extension Point:** *PIN rejected* in `UC01` when `[3 consecutive wrong PINs]`.
- **Flow:** System sets the card status to `Blocked`, persists the account, displays `"Card blocked after 3 incorrect PINs"`, and ends the login attempt. Card remains unusable until unblocked by a Bank Admin (`UC12`).

#### UC17: Validate Transaction *(«include» from UC19)*
- **FRs / NFRs:** FR17, NFR04, NFR09
- **Flow:** Checks all applicable business rules (positive amounts, 100 EGP multiples, 8,000 EGP daily withdrawal limit, sufficient account balance, sufficient ATM cash, valid non-self destination account) before any balance is modified.

#### UC18: Display Receipt *(«include» from UC19)*
- **FRs:** FR09
- **Flow:** After a successful money transaction is persisted, displays a console receipt containing: Transaction ID, timestamp, transaction type, amount, source account number (and destination account number for transfers), and updated balance.

#### UC19: *Perform Money Transaction* *(abstract)*
- **FRs:** FR09, FR17
- **Flow:** Abstract base use case specialized by `UC03` (Withdraw), `UC04` (Deposit), and `UC05` (Transfer). Encapsulates the common pipeline: validate (`UC17`) → apply & persist → record transaction → display receipt (`UC18`).

---

## 5. UML Relationships

- **Association:** Solid line connecting `Customer` or `Bank Admin` to their use cases. `UC09 (Log Out)` connects to both actors independently ("either actor can log out").
- **Generalization:** `UC03`, `UC04`, and `UC05` specialize abstract `UC19` (hollow triangle pointing to `UC19`), inheriting both `«include»` relationships cleanly.
- **Include (`«include»`):** `UC19 → UC17` (mandatory validation) and `UC19 → UC18` (mandatory receipt on success).
- **Extend (`«extend»`):** `UC16 → UC01` at extension point *PIN rejected* with guard `[3 consecutive wrong PINs]`. `UC16` (automatic card block) and `UC12` (manual admin block/unblock) are independent.

---

## 6. Requirements Traceability Matrix (`FR01`–`FR19`)

| FR ID | Functional Requirement | Responsible Entity (PDF) | Use Case ID | Use Case Name |
| :--- | :--- | :--- | :--- | :--- |
| **FR01** | Log in using a card number and 4-digit PIN. | Customer | UC01 | Customer Login |
| **FR02** | Block a card after 3 consecutive incorrect PIN attempts. | System | UC16 (extends UC01) | Block Card |
| **FR03** | Check account balance. | Customer | UC02 | Check Account Balance |
| **FR04** | Withdraw cash from an account. | Customer | UC03 | Withdraw Cash |
| **FR05** | Deposit money into an account. | Customer | UC04 | Deposit Money |
| **FR06** | Transfer money to another account. | Customer | UC05 | Transfer Money |
| **FR07** | Change the account PIN. | Customer | UC06 | Change PIN |
| **FR08** | View a mini statement containing the last 5 transactions. | Customer | UC07 | View Mini Statement |
| **FR09** | Display a transaction receipt after every successful money transaction. | System | UC18 (included by UC19; UC03–UC05) | Display Receipt |
| **FR10** | Log out of the system. | Customer, Admin | UC09 | Log Out |
| **FR11** | Log in using administrator credentials. | Admin | UC10 | Admin Login |
| **FR12** | Create a new customer account and issue a card. | Admin | UC11 | Create Account & Issue Card |
| **FR13** | Block or unblock a customer card. | Admin | UC12 | Block / Unblock Card |
| **FR14** | Refill the ATM cash balance. | Admin | UC13 | Refill & View ATM Cash |
| **FR15** | View all system transactions. | Admin | UC14 | View All Transactions |
| **FR16** | View basic account information. | Customer | UC08 | View Account Information |
| **FR17** | Validate transaction amounts and account balances before processing transactions. | System | UC17 (included by UC19; UC03–UC05) | Validate Transaction |
| **FR18** | View the remaining cash available in the ATM. | Admin | UC13 | Refill & View ATM Cash |
| **FR19** | Search for a customer account using its account number. | Admin | UC15 | Search Customer Account |

---

## 7. Resolved Design Decisions

The items below clarify implementation details not explicitly specified in the requirements PDF. They are **team design decisions** (not original PDF requirements) aligned with the sequence diagrams and C++14 CSV architecture:

| # | Question | Resolved Design Decision |
| :---: | :--- | :--- |
| 1 | **Old PIN verification on Change PIN (`UC06`)** | Customer must enter and verify the current PIN before setting a new 4-digit PIN (which must differ from the old PIN per Business Rule 5). All PIN entries are masked (NFR03). |
| 2 | **Wrong-PIN counter lifecycle (`UC01`, `UC12`, `UC16`)** | Counter increments and saves on each failed attempt, persists across restarts (NFR05), and resets to `0` on successful login (matching `atm_cash_withdrawal.svg` / `atm_fund_transfer.svg`) or when a Bank Admin unblocks the card (`UC12`). |
| 3 | **8,000 EGP daily withdrawal limit scope (`UC03`)** | Tracked **per account** (`getWithdrawnToday(accountNo)` in `atm_cash_withdrawal.svg`) across the current local calendar date (`YYYY-MM-DD`), resetting at `00:00` local time. |
| 4 | **Admin login security (`UC10`)** | Admin password input is masked on the console; after 3 consecutive failed attempts in a session, the user is returned to the main welcome screen (no permanent lockout of the sole admin account). |
| 5 | **Admin credentials storage (`UC10`)** | Seeded/stored as non-sensitive simulation credentials in local configuration/CSV (no real credentials). |
| 6 | **Basic account information fields (`UC08`)** | Displays: Account Number, Customer Name, Card Number, Card Status (`Active`/`Blocked`), and Current Balance. Never displays the PIN. |
| 7 | **Transaction receipt fields (`UC18`)** | Displays: Transaction ID, Date/Time, Type (`WITHDRAWAL`/`DEPOSIT`/`TRANSFER`), Amount, Source Account (and Destination Account for transfers), and Updated Balance. |
| 8 | **Account creation fields & card multiplicity (`UC11`)** | **1:1 Account-to-Card** relationship (matching `findByCardNumber()` in the sequence diagrams). Requires: Customer Name, Initial Balance (≥ 0), unique Account Number & Card Number, and initial 4-digit PIN. |
| 9 | **Transfer visibility in Mini Statement (`UC05`, `UC07`)** | Transfers record both source and destination accounts, so a transfer appears in **both** the sender's and recipient's mini statements (`FR08`) as well as the Admin transaction log (`FR15`). |
| 10 | **Persistence & `UC13` grouping** | Transaction recording and file saving (Business Rule 9, NFR05) are internal system responsibilities rather than standalone use cases. `UC13` groups `FR14` and `FR18` into one cohesive ATM cash management use case. |
