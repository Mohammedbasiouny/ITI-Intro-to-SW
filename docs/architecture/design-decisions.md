# Design Decisions & UML Resolution (ATM-30)

Decisions follow the priority order: Requirements (`FR`/`NFR`) -> Use Cases (`UC`) -> Business Rules -> UML -> Implementation.

## 1. Interface Decisions (C++14 Alignment with Class Diagram)

| Decision | Choice | Reason |
| :--- | :--- | :--- |
| **Obsolete placeholders** | Removed empty `BankAccount`, `AuthenticationService`, `FileStorage`, `ConsoleUI` files. | Approved [class-diagram.pdf](../uml/class/class-diagram.pdf) defines `Account`, `Card`, `FileManager`, `ATMSystem`. |
| **`Bank::createCustomer` (`UC11`, `ATM-22`)** | `createCustomer(name, initialPin, initialBalance = 0.0, accNo = "", cardNo = "")` | Preserves the 2-argument UML call while supporting `UC11` initial balance and custom/duplicate-checked IDs. |
| **`FileManager` persistence (`NFR04`, `NFR05`, `ATM-28`, `ATM-29`)** | `bool load(Bank& bank, ATM& atm)` and `bool save(const Bank& bank, const ATM& atm)` | Pass-by-reference is required in C++; `bool` surfaces load/save failures without `friend` classes, global state, or custom exceptions. |
| **Customer operation ownership** | `Bank` owns `deposit`, `transfer`, `getMiniStatement`; `ATM` owns `login`, `logout`, `withdraw`, `refill`, `getCash`, `printReceipt`. Added `ATM::getCurrentCardNo()` and `Bank::findAccountByCard()`. | Matches the Class Diagram without duplicating `Bank` wrappers on `ATM`, while allowing `ATM::withdraw` and `ATMSystem` to resolve the logged-in account. |
| **Minimal C++14 additions** | `virtual ~User() = default`, constructors, `Account::getAccountNumber()`/`getCard()`, `Card::getCardNumber()`, `Transaction` getters. | Bare minimum required for C++14 inheritance, lookup, and compilation. |
| **Temporary `TODO` stubs** | Unimplemented methods throw `std::logic_error("TODO ...")`. | Prevents misleading silent `false`/`""`/`nullptr` returns; feature owners replace stubs with normal return logic. |

---

## 2. Resolved Behavioral UML Conflicts

1. **Deposit & ATM Cash (`Deposit_Activity_Diagram` vs. `FR05`, `UC04`, `ATM-24`):**
   - **Resolution:** Deposit credits only the customer's account balance and does **not** add to `ATM::availableCash` (ATM cash is refilled only by Admin `FR14`/`ATM::refill`).
   - **Updated UML sources:** Removed `"add amount to ATM cash"` from `Deposit_Activity_Diagram.drawio` and `Transfer_Deposit_Activity_Diagrams.drawio` (Deposit tab). Re-export PNG from Draw.io.
2. **Post-Transaction Logout (`Sequence Diagrams` step 70 vs. `FR10`, `UC01`, `UC09`):**
   - **Resolution:** Customer stays in the Customer Menu after a withdrawal or transfer until explicitly selecting Log Out (`UC09`).
   - **UML note:** Sequence `.svg` files have no editable `.puml` source in the repo, so they were left untouched and noted in [docs/uml/sequence/README.md](../uml/sequence/README.md).
3. **Daily Withdrawal Limit Wording (`withdraw_Activity_Diagram` vs. Business Rule 1):**
   - **Resolution:** Successful withdrawals **add** `amount` to `withdrawnToday` (checked against the 8,000 EGP/day limit).
   - **Updated UML source:** Fixed label in `withdraw_Activity_Diagram.drawio` (`"add amount to daily withdraw amount"`). Re-export PNG from Draw.io.

---

## 3. Pending Team Decisions

1. **Persistence internals (`ATM-28`, `ATM-29`, `ATM-32`):** Agree on CSV schemas (including ATM cash and admin credentials) and minimal getters/loaders on `Bank`, `Account`, `Card`, and `ATM` for `FileManager`.
2. **User-facing error propagation (`NFR01`, `ATM-31`, `ATM-32`):** Agree on how `Bank`/`ATM` report specific validation failures to `ATMSystem` (e.g., `getLastError()` or status enum).
3. **Optional `bool` returns on `ATM::refill` (`UC13`) and `Bank::setCardBlocked` (`UC12`):** Currently `void` per Class Diagram; confirm if callers need `bool` feedback.
