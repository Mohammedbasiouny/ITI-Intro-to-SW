# Class Diagram

**Purpose:** UML class diagram modeling the domain entities, services, persistence, and application controller of the **ATM & Banking Simulation System**.

## Files

- [class-diagram.svg](class-diagram.svg) — Exported UML Class Diagram image.
- [class-diagram.pdf](class-diagram.pdf) — Exported UML Class Diagram (PDF).
- `README.md` — This document.

## Diagram Preview

![ATM & Banking System Class Diagram](class-diagram.svg)

## Overview

- **Application & storage:** `ATMSystem` coordinates the application and owns `Bank`, `ATM`, and `FileManager`. `FileManager` loads and saves `Bank` and `ATM` state.
- **Models:** abstract `User` is specialized by `Customer` and `Admin`. `Account` is linked to one `Card` and tracks daily withdrawals. `Transaction` uses the `TransactionType` enumeration (`WITHDRAWAL`, `DEPOSIT`, `TRANSFER`).
- **Services:** `Bank` manages accounts, customers, admins, and transactions. `ATM` handles card sessions, available cash, withdrawals, refills, and receipts.
- **Key rules:** `Card::verifyPin()` resets failed attempts on success and blocks the card after 3 consecutive failures. `Card::changePin()` requires a 4-digit PIN different from the old one. `Bank::createCustomer()` creates and links a new `Account` and `Card`.
